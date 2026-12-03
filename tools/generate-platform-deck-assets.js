const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

const assetDir = path.resolve(
  __dirname,
  '../assets/ui/character-selection/platform3d/display-platform',
);
const texturePath = path.join(assetDir, 'display-platform-deck.png');
const sourceMeshes = ['primitive_2_0.r3d', 'primitive_3_0.r3d'];
const size = 1024;

function crc32(buffer) {
  let crc = 0xffffffff;
  for (const byte of buffer) {
    crc ^= byte;
    for (let bit = 0; bit < 8; ++bit)
      crc = (crc >>> 1) ^ (0xedb88320 & -(crc & 1));
  }
  return (crc ^ 0xffffffff) >>> 0;
}

function pngChunk(type, data) {
  const name = Buffer.from(type, 'ascii');
  const chunk = Buffer.alloc(12 + data.length);
  chunk.writeUInt32BE(data.length, 0);
  name.copy(chunk, 4);
  data.copy(chunk, 8);
  chunk.writeUInt32BE(crc32(chunk.subarray(4, 8 + data.length)), 8 + data.length);
  return chunk;
}

function createDeckTexture() {
  const scanlines = Buffer.alloc((size * 4 + 1) * size);
  const center = (size - 1) / 2;
  const outerRadius = size * 0.49;
  const ringRadii = [0.305, 0.315, 0.438, 0.446, 0.468, 0.476];
  const sectorCount = 32;

  for (let y = 0; y < size; ++y) {
    const row = y * (size * 4 + 1);
    scanlines[row] = 0;
    for (let x = 0; x < size; ++x) {
      const dx = (x - center) / size;
      const dy = (y - center) / size;
      const radius = Math.hypot(dx, dy);
      const pixel = row + 1 + x * 4;
      if (radius >= outerRadius)
        continue;

      const angle = (Math.atan2(dy, dx) + Math.PI * 2) % (Math.PI * 2);
      const sector = angle / (Math.PI * 2) * sectorCount;
      const localSector = sector - Math.floor(sector);
      const radialBand = Math.floor(radius / 0.108);
      const panelTone = (Math.floor(sector) + radialBand) % 2;
      const softVariation = Math.sin(x * 0.041 + y * 0.027) * 1.5;
      let color = panelTone
        ? [35 + softVariation, 45 + softVariation, 59 + softVariation]
        : [40 + softVariation, 51 + softVariation, 66 + softVariation];

      // Fine panel joints stay low-contrast so the deck reads as one surface.
      const panelSeam = localSector < 0.006 ||
        Math.abs(radius / 0.108 - Math.round(radius / 0.108)) < 0.002;
      if (panelSeam)
        color = [22, 30, 41];

      // Restrained cyan guide rings with a narrow warm outer accent.
      if (ringRadii.some(r => Math.abs(radius - r) < 0.0014))
        color = radius > 0.46 ? [181, 103, 54] : [75, 130, 157];
      if (Math.abs(radius - 0.461) < 0.0012)
        color = [91, 61, 45];

      // Small amber index marks, rather than the oversized radial bars.
      const markerSector = Math.abs(localSector - 0.5) < 0.018;
      if (radius > 0.443 && radius < 0.456 && markerSector)
        color = [211, 137, 68];

      // A quiet center hub gives the radial layout a deliberate focal point.
      if (radius > 0.105 && radius < 0.11)
        color = [83, 111, 129];
      if (radius < 0.085) {
        const hubRing = Math.abs(radius - 0.078) < 0.002;
        color = hubRing ? [77, 126, 151] : [32, 43, 57];
      }

      scanlines[pixel] = Math.max(0, Math.min(255, color[0]));
      scanlines[pixel + 1] = Math.max(0, Math.min(255, color[1]));
      scanlines[pixel + 2] = Math.max(0, Math.min(255, color[2]));
      scanlines[pixel + 3] = 255;
    }
  }

  const ihdr = Buffer.alloc(13);
  ihdr.writeUInt32BE(size, 0);
  ihdr.writeUInt32BE(size, 4);
  ihdr[8] = 8;
  ihdr[9] = 6;
  const png = Buffer.concat([
    Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]),
    pngChunk('IHDR', ihdr),
    pngChunk('IDAT', zlib.deflateSync(scanlines, {level: 9})),
    pngChunk('IEND', Buffer.alloc(0)),
  ]);
  fs.writeFileSync(texturePath, png);
}

function addPlanarUv(sourcePath) {
  const source = fs.readFileSync(sourcePath);
  if (source.length < 10 || source.readInt32LE(0) !== 1)
    throw new Error(`${sourcePath}: unsupported R3D header`);
  if (source[5] !== 0)
    throw new Error(`${sourcePath}: expected a mesh without existing UV coordinates`);

  const vertexCount = source.readInt32LE(6);
  const oldVertexSize = 24;
  const newVertexSize = 32;
  const oldFaceOffset = 10 + vertexCount * oldVertexSize;
  if (vertexCount <= 0 || oldFaceOffset + 4 > source.length)
    throw new Error(`${sourcePath}: invalid vertex count`);

  const output = Buffer.alloc(source.length + vertexCount * 8);
  source.copy(output, 0, 0, 10);
  output[5] = 1;
  for (let i = 0; i < vertexCount; ++i) {
    const oldOffset = 10 + i * oldVertexSize;
    const newOffset = 10 + i * newVertexSize;
    source.copy(output, newOffset, oldOffset, oldOffset + oldVertexSize);
    const x = source.readFloatLE(oldOffset);
    const z = source.readFloatLE(oldOffset + 8);
    output.writeFloatLE(Math.max(0, Math.min(1, 0.5 + x / 50)), newOffset + 24);
    output.writeFloatLE(Math.max(0, Math.min(1, 0.5 + z / 50)), newOffset + 28);
  }
  source.copy(output, 10 + vertexCount * newVertexSize, oldFaceOffset);

  const outputPath = path.join(assetDir, `textured_${path.basename(sourcePath)}`);
  fs.writeFileSync(outputPath, output);
  return {outputPath, vertexCount, bytes: output.length};
}

fs.mkdirSync(assetDir, {recursive: true});
createDeckTexture();
const outputs = sourceMeshes.map(name => addPlanarUv(path.join(assetDir, name)));
for (const output of outputs)
  console.log(`${path.basename(output.outputPath)}: ${output.vertexCount} UV-mapped vertices, ${output.bytes} bytes`);
console.log(`${path.basename(texturePath)}: ${fs.statSync(texturePath).size} bytes`);
