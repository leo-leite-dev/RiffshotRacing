const fs = require('fs');
const path = require('path');

const sourceRoot = path.resolve(process.argv[2] || 'References/planets');
const outputRoot = path.resolve(process.argv[3] || 'assets/ui/character-selection/planets3d');
const assetKind = process.argv[4] || 'planets';

const planetModels = [
  ['axel-ryder', 'axel_rider_planet.glb'],
  ['brok-thorn', 'brok_thorn_planet.glb'],
  ['cyber-dragon', 'cyber_dragon_planet.glb'],
  ['dagger-raven', 'dagger_raven_planet.glb'],
  ['drax-mare', 'drak_mare_planet.glb'],
  ['leonard-lyon', 'leonard_lyon_planet.glb'],
  ['neon-kira', 'neon_kira_planet.glb'],
  ['vyra-noctis', 'vyra_noctis_planet.glb']
];
const vehicleModels = [
  ['axel-ryder', 'axel-ryder-tripo-v1.glb'],
  ['brok-thorn', 'brok_thorn.glb'],
  ['leonard-lyon', 'leonard_lyon.glb'],
  ['neon-kira', 'neon_kira.glb']
];
const displayPlatformModels = [
  ['display-platform', 'sci-fi_display_base_stl_file.glb']
];
const pilots = assetKind === 'vehicles' ? vehicleModels
  : assetKind === 'display-platform' ? displayPlatformModels : planetModels;

function readGlb(filePath) {
  const bytes = fs.readFileSync(filePath);
  if (bytes.toString('ascii', 0, 4) !== 'glTF' || bytes.readUInt32LE(4) !== 2)
    throw new Error(`${filePath}: expected a binary glTF 2.0 file`);

  let offset = 12;
  let json = null;
  let bin = null;
  while (offset + 8 <= bytes.length) {
    const size = bytes.readUInt32LE(offset);
    const type = bytes.readUInt32LE(offset + 4);
    offset += 8;
    if (offset + size > bytes.length)
      throw new Error(`${filePath}: chunk exceeds file length`);
    const chunk = bytes.subarray(offset, offset + size);
    if (type === 0x4e4f534a)
      json = JSON.parse(chunk.toString('utf8'));
    else if (type === 0x004e4942)
      bin = chunk;
    offset += size;
  }
  if (!json || !bin)
    throw new Error(`${filePath}: missing JSON or BIN chunk`);
  return { json, bin };
}

function readComponent(buffer, offset, type, normalized) {
  let value;
  switch (type) {
    case 5120: value = buffer.readInt8(offset); break;
    case 5121: value = buffer.readUInt8(offset); break;
    case 5122: value = buffer.readInt16LE(offset); break;
    case 5123: value = buffer.readUInt16LE(offset); break;
    case 5125: value = buffer.readUInt32LE(offset); break;
    case 5126: value = buffer.readFloatLE(offset); break;
    default: throw new Error(`unsupported glTF component type ${type}`);
  }
  if (!normalized || type === 5126)
    return value;
  if (type === 5120)
    return Math.max(value / 127, -1);
  if (type === 5121)
    return value / 255;
  if (type === 5122)
    return Math.max(value / 32767, -1);
  if (type === 5123)
    return value / 65535;
  if (type === 5125)
    return value / 4294967295;
  return value;
}

function accessorValues(gltf, bin, accessorIndex) {
  const accessor = gltf.accessors[accessorIndex];
  if (!accessor)
    throw new Error(`missing glTF accessor ${accessorIndex}`);
  if (accessor.sparse)
    throw new Error(`sparse accessor ${accessorIndex} is not supported`);
  const components = {SCALAR: 1, VEC2: 2, VEC3: 3, VEC4: 4}[accessor.type];
  const componentSize = {5120: 1, 5121: 1, 5122: 2, 5123: 2, 5125: 4, 5126: 4}[accessor.componentType];
  if (!components || !componentSize)
    throw new Error(`unsupported accessor ${accessorIndex}: ${accessor.type}/${accessor.componentType}`);
  const view = gltf.bufferViews[accessor.bufferView];
  const start = (view.byteOffset || 0) + (accessor.byteOffset || 0);
  const stride = view.byteStride || components * componentSize;
  const result = new Array(accessor.count);
  for (let i = 0; i < accessor.count; ++i) {
    const vector = new Array(components);
    for (let c = 0; c < components; ++c)
      vector[c] = readComponent(bin, start + i * stride + c * componentSize, accessor.componentType, accessor.normalized);
    result[i] = vector;
  }
  return result;
}

function componentCount(gltf, accessorIndex) {
  const accessor = gltf.accessors[accessorIndex];
  return accessor.type === 'SCALAR' ? 1 : Number(accessor.type.slice(3));
}

function matIdentity() {
  return [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1];
}

function matMultiply(a, b) {
  const result = new Array(16).fill(0);
  for (let c = 0; c < 4; ++c)
    for (let r = 0; r < 4; ++r)
      for (let k = 0; k < 4; ++k)
        result[c * 4 + r] += a[k * 4 + r] * b[c * 4 + k];
  return result;
}

function nodeMatrix(node) {
  if (node.matrix)
    return node.matrix.slice();
  const t = node.translation || [0, 0, 0];
  const q = node.rotation || [0, 0, 0, 1];
  const s = node.scale || [1, 1, 1];
  const x = q[0], y = q[1], z = q[2], w = q[3];
  return [
    (1 - 2 * (y * y + z * z)) * s[0], (2 * (x * y + z * w)) * s[0], (2 * (x * z - y * w)) * s[0], 0,
    (2 * (x * y - z * w)) * s[1], (1 - 2 * (x * x + z * z)) * s[1], (2 * (y * z + x * w)) * s[1], 0,
    (2 * (x * z + y * w)) * s[2], (2 * (y * z - x * w)) * s[2], (1 - 2 * (x * x + y * y)) * s[2], 0,
    t[0], t[1], t[2], 1
  ];
}

function transformPoint(matrix, point) {
  const x = point[0], y = point[1], z = point[2];
  return [
    matrix[0] * x + matrix[4] * y + matrix[8] * z + matrix[12],
    matrix[1] * x + matrix[5] * y + matrix[9] * z + matrix[13],
    matrix[2] * x + matrix[6] * y + matrix[10] * z + matrix[14]
  ];
}

function quatFromMatrix(m) {
  const sx = Math.hypot(m[0], m[1], m[2]) || 1;
  const sy = Math.hypot(m[4], m[5], m[6]) || 1;
  const sz = Math.hypot(m[8], m[9], m[10]) || 1;
  const a00 = m[0] / sx, a01 = m[4] / sy, a02 = m[8] / sz;
  const a10 = m[1] / sx, a11 = m[5] / sy, a12 = m[9] / sz;
  const a20 = m[2] / sx, a21 = m[6] / sy, a22 = m[10] / sz;
  const trace = a00 + a11 + a22;
  let x, y, z, w;
  if (trace > 0) {
    const s = Math.sqrt(trace + 1) * 2;
    w = 0.25 * s; x = (a21 - a12) / s; y = (a02 - a20) / s; z = (a10 - a01) / s;
  } else if (a00 > a11 && a00 > a22) {
    const s = Math.sqrt(1 + a00 - a11 - a22) * 2;
    w = (a21 - a12) / s; x = 0.25 * s; y = (a01 + a10) / s; z = (a02 + a20) / s;
  } else if (a11 > a22) {
    const s = Math.sqrt(1 + a11 - a00 - a22) * 2;
    w = (a02 - a20) / s; x = (a01 + a10) / s; y = 0.25 * s; z = (a12 + a21) / s;
  } else {
    const s = Math.sqrt(1 + a22 - a00 - a11) * 2;
    w = (a10 - a01) / s; x = (a02 + a20) / s; y = (a12 + a21) / s; z = 0.25 * s;
  }
  return [x, y, z, w];
}

function nodeTrs(node) {
  if (!node.matrix) {
    return {
      t: node.translation || [0, 0, 0],
      r: node.rotation || [0, 0, 0, 1],
      s: node.scale || [1, 1, 1]
    };
  }
  const m = node.matrix;
  return {t: [m[12], m[13], m[14]], r: quatFromMatrix(m), s: [
    Math.hypot(m[0], m[1], m[2]), Math.hypot(m[4], m[5], m[6]), Math.hypot(m[8], m[9], m[10])
  ]};
}

function xmlEscape(value) {
  return String(value).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;').replace(/'/g, '&apos;');
}

function formatFloat(value) {
  return Number.isFinite(value) ? Number(value).toPrecision(9) : '0';
}

function extractImages(gltf, bin, outputDir) {
  const paths = [];
  (gltf.images || []).forEach((image, i) => {
    let bytes;
    let mime = image.mimeType || '';
    if (image.bufferView !== undefined) {
      const view = gltf.bufferViews[image.bufferView];
      bytes = bin.subarray(view.byteOffset || 0, (view.byteOffset || 0) + view.byteLength);
    } else if (image.uri && image.uri.startsWith('data:')) {
      const match = image.uri.match(/^data:([^;,]+);base64,(.*)$/);
      if (!match) throw new Error(`unsupported data URI for image ${i}`);
      mime = match[1]; bytes = Buffer.from(match[2], 'base64');
    } else if (image.uri) {
      const imagePath = path.resolve(path.dirname(image.sourcePath || ''), decodeURIComponent(image.uri));
      bytes = fs.readFileSync(imagePath);
      mime = mime || (path.extname(image.uri).toLowerCase() === '.jpg' ? 'image/jpeg' : 'image/png');
    } else {
      throw new Error(`image ${i} has no source`);
    }
    const ext = mime === 'image/jpeg' ? '.jpg' : mime === 'image/png' ? '.png' : null;
    if (!ext) throw new Error(`unsupported embedded image MIME type ${mime}`);
    const filename = `image_${i}${ext}`;
    fs.writeFileSync(path.join(outputDir, filename), bytes);
    paths.push(filename);
  });
  return paths;
}

function imageForTexture(gltf, imagePaths, textureInfo) {
  if (!textureInfo) return '-';
  const texture = gltf.textures[textureInfo.index];
  if (!texture) throw new Error(`missing glTF texture ${textureInfo.index}`);
  return imagePaths[texture.source] || '-';
}

function materialTextureAndUv(gltf, materialIndex) {
  const material = gltf.materials?.[materialIndex] || {};
  const pbr = material.pbrMetallicRoughness || {};
  const specGloss = material.extensions?.KHR_materials_pbrSpecularGlossiness || {};
  const texInfo = pbr.baseColorTexture || specGloss.diffuseTexture || null;
  return {texInfo, uv: texInfo?.texCoord || 0};
}

function buildTriangles(mode, indices) {
  if (mode === 4) {
    if (indices.length % 3 !== 0) throw new Error('triangle index count is not divisible by 3');
    return indices;
  }
  const triangles = [];
  if (mode === 5) {
    for (let i = 2; i < indices.length; ++i) {
      if (i & 1) triangles.push(indices[i - 1], indices[i - 2], indices[i]);
      else triangles.push(indices[i - 2], indices[i - 1], indices[i]);
    }
    return triangles;
  }
  if (mode === 6) {
    for (let i = 2; i < indices.length; ++i) triangles.push(indices[0], indices[i - 1], indices[i]);
    return triangles;
  }
  throw new Error(`unsupported indexed primitive mode ${mode}`);
}

function writeR3d(filePath, vertices, normals, uvs, triangleIndices) {
  const texcoords = !!uvs;
  const faceCount = triangleIndices.length / 3;
  const vertexSize = texcoords ? 32 : 24;
  const headerSize = 4 + 1 + 1 + 4;
  const faceHeader = 4;
  const materialBytes = 4 + 4 + 4 + 4;
  const buffer = Buffer.alloc(headerSize + vertices.length * vertexSize + faceHeader + faceCount * 12 + materialBytes);
  let offset = 0;
  buffer.writeInt32LE(1, offset); offset += 4;
  buffer.writeUInt8(0, offset++); // not marked as left-handed source data
  buffer.writeUInt8(texcoords ? 1 : 0, offset++);
  buffer.writeInt32LE(vertices.length, offset); offset += 4;
  for (let i = 0; i < vertices.length; ++i) {
    for (const value of vertices[i]) { buffer.writeFloatLE(value, offset); offset += 4; }
    for (const value of normals[i]) { buffer.writeFloatLE(value, offset); offset += 4; }
    if (texcoords)
      for (const value of uvs[i]) { buffer.writeFloatLE(value, offset); offset += 4; }
  }
  buffer.writeInt32LE(faceCount, offset); offset += 4;
  for (const index of triangleIndices) { buffer.writeUInt32LE(index, offset); offset += 4; }
  buffer.writeInt32LE(1, offset); offset += 4;
  buffer.writeInt32LE(0, offset); offset += 4; // material id
  buffer.writeInt32LE(0, offset); offset += 4; // first face
  buffer.writeInt32LE(faceCount, offset);
  fs.writeFileSync(filePath, buffer);
}

function computeNormals(vertices, indices) {
  const normals = vertices.map(() => [0, 0, 0]);
  for (let i = 0; i < indices.length; i += 3) {
    const ia = indices[i], ib = indices[i + 1], ic = indices[i + 2];
    const a = vertices[ia], b = vertices[ib], c = vertices[ic];
    const ab = [b[0] - a[0], b[1] - a[1], b[2] - a[2]];
    const ac = [c[0] - a[0], c[1] - a[1], c[2] - a[2]];
    const n = [ab[1] * ac[2] - ab[2] * ac[1], ab[2] * ac[0] - ab[0] * ac[2], ab[0] * ac[1] - ab[1] * ac[0]];
    for (const index of [ia, ib, ic])
      for (let k = 0; k < 3; ++k) normals[index][k] += n[k];
  }
  return normals.map(n => {
    const length = Math.hypot(n[0], n[1], n[2]) || 1;
    return n.map(value => value / length);
  });
}

function writePointCloud(filePath, positions, colors) {
  const buffer = Buffer.alloc(12 + positions.length * 16);
  buffer.write('PNTS', 0, 'ascii');
  buffer.writeUInt32LE(1, 4);
  buffer.writeUInt32LE(positions.length, 8);
  let offset = 12;
  for (let i = 0; i < positions.length; ++i) {
    for (const value of positions[i]) { buffer.writeFloatLE(value, offset); offset += 4; }
    const color = colors?.[i] || [1, 1, 1, 1];
    const r = Math.round(Math.max(0, Math.min(1, color[0])) * 255);
    const g = Math.round(Math.max(0, Math.min(1, color[1])) * 255);
    const b = Math.round(Math.max(0, Math.min(1, color[2])) * 255);
    const a = Math.round(Math.max(0, Math.min(1, color[3] ?? 1)) * 255);
    buffer.writeUInt32LE(((a << 24) | (r << 16) | (g << 8) | b) >>> 0, offset);
    offset += 4;
  }
  fs.writeFileSync(filePath, buffer);
}

function emitPlanet(pilot, sourceFile) {
  const sourcePath = path.resolve(sourceRoot, sourceFile);
  const {json: gltf, bin} = readGlb(sourcePath);
  const outputDir = path.join(outputRoot, pilot);
  fs.mkdirSync(outputDir, {recursive: true});
  const imagePaths = extractImages(gltf, bin, outputDir);
  const accessors = gltf.accessors || [];
  const parentIndices = new Array((gltf.nodes || []).length).fill(-1);
  (gltf.nodes || []).forEach((node, parent) => (node.children || []).forEach(child => { parentIndices[child] = parent; }));
  const localMatrices = (gltf.nodes || []).map(nodeMatrix);
  const worldMatrices = new Array(localMatrices.length);
  const resolving = new Set();
  function worldMatrix(index) {
    if (worldMatrices[index]) return worldMatrices[index];
    if (resolving.has(index)) throw new Error(`${sourceFile}: node cycle at ${index}`);
    resolving.add(index);
    const parent = parentIndices[index];
    worldMatrices[index] = parent < 0 ? localMatrices[index] : matMultiply(worldMatrix(parent), localMatrices[index]);
    resolving.delete(index);
    return worldMatrices[index];
  }

  let min = [Infinity, Infinity, Infinity], max = [-Infinity, -Infinity, -Infinity];
  for (let nodeIndex = 0; nodeIndex < gltf.nodes.length; ++nodeIndex) {
    const mesh = gltf.meshes?.[gltf.nodes[nodeIndex].mesh];
    if (!mesh) continue;
    const world = worldMatrix(nodeIndex);
    for (const primitive of mesh.primitives) {
      const positions = accessorValues(gltf, bin, primitive.attributes.POSITION);
      for (const position of positions) {
        const point = transformPoint(world, position);
        for (let axis = 0; axis < 3; ++axis) {
          min[axis] = Math.min(min[axis], point[axis]);
          max[axis] = Math.max(max[axis], point[axis]);
        }
      }
    }
  }
  if (!Number.isFinite(min[0])) throw new Error(`${sourceFile}: scene contains no mesh vertices`);
  const center = min.map((value, axis) => (value + max[axis]) / 2);
  const extent = Math.max(max[0] - min[0], max[1] - min[1], max[2] - min[2]);
  const fit = 1 / (extent || 1);

  const materials = (gltf.materials || []).map((material, index) => {
    const pbr = material.pbrMetallicRoughness || {};
    const specGloss = material.extensions?.KHR_materials_pbrSpecularGlossiness || {};
    const base = pbr.baseColorTexture || specGloss.diffuseTexture;
    const emissive = material.emissiveTexture;
    const baseImage = imageForTexture(gltf, imagePaths, base);
    const emissiveImage = imageForTexture(gltf, imagePaths, emissive);
    const normalImage = imageForTexture(gltf, imagePaths, material.normalTexture);
    const metallicImage = imageForTexture(gltf, imagePaths, pbr.metallicRoughnessTexture);
    const occlusionImage = imageForTexture(gltf, imagePaths, material.occlusionTexture);
    const color = pbr.baseColorFactor || specGloss.diffuseFactor || [1, 1, 1, 1];
    const emissiveColor = material.emissiveFactor || [0, 0, 0];
    const alphaMode = material.alphaMode || 'OPAQUE';
    return {index, baseImage, emissiveImage, normalImage, metallicImage, occlusionImage,
      color, emissiveColor, alphaMode, alphaCutoff: material.alphaCutoff ?? 0.5,
      doubleSided: !!material.doubleSided, metallic: pbr.metallicFactor ?? 1,
      roughness: pbr.roughnessFactor ?? 1,
      emissiveStrength: material.extensions?.KHR_materials_emissive_strength?.emissiveStrength ?? 1,
      texCoord: base?.texCoord ?? emissive?.texCoord ?? 0};
  });

  const primitives = [];
  for (let nodeIndex = 0; nodeIndex < gltf.nodes.length; ++nodeIndex) {
    const mesh = gltf.meshes?.[gltf.nodes[nodeIndex].mesh];
    if (!mesh) continue;
    for (let primitiveIndex = 0; primitiveIndex < mesh.primitives.length; ++primitiveIndex) {
      const primitive = mesh.primitives[primitiveIndex];
      const mode = primitive.mode ?? 4;
      const positions = accessorValues(gltf, bin, primitive.attributes.POSITION);
      if (mode === 0) {
        const colors = primitive.attributes.COLOR_0 === undefined ? null : accessorValues(gltf, bin, primitive.attributes.COLOR_0);
        const filename = `primitive_${nodeIndex}_${primitiveIndex}.pnt`;
        writePointCloud(path.join(outputDir, filename), positions, colors);
        primitives.push({node: nodeIndex, kind: 'POINTS', filename, material: primitive.material ?? -1});
        continue;
      }
      let indices = primitive.indices === undefined ? positions.map((_, index) => index) : accessorValues(gltf, bin, primitive.indices).map(v => v[0]);
      indices = buildTriangles(mode, indices);
      const normals = primitive.attributes.NORMAL === undefined ? computeNormals(positions, indices) : accessorValues(gltf, bin, primitive.attributes.NORMAL);
      const materialIndex = primitive.material ?? -1;
      const material = materialIndex < 0 ? null : materials[materialIndex];
      const {texInfo: baseTexture, uv: baseTexCoord} = materialTextureAndUv(gltf, materialIndex);
      const uvSemantic = `TEXCOORD_${baseTexture ? baseTexCoord : 0}`;
      let uvs = primitive.attributes[uvSemantic] === undefined ? null : accessorValues(gltf, bin, primitive.attributes[uvSemantic]);
      if (!uvs && primitive.attributes.TEXCOORD_0 !== undefined)
        uvs = accessorValues(gltf, bin, primitive.attributes.TEXCOORD_0);
      const filename = `primitive_${nodeIndex}_${primitiveIndex}.r3d`;
      writeR3d(path.join(outputDir, filename), positions, normals, uvs, indices);
      primitives.push({node: nodeIndex, kind: 'MESH', filename, material: materialIndex});

      const materialSource = materialIndex < 0 ? null : gltf.materials[materialIndex];
      const emissiveFactor = materialSource?.emissiveFactor || [0, 0, 0];
      const hasEmission = !!materialSource?.emissiveTexture || emissiveFactor.some(value => value > 0);
      if (hasEmission) {
        const emissiveTexCoord = materialSource?.emissiveTexture?.texCoord ?? baseTexCoord;
        const emissiveUvSemantic = `TEXCOORD_${emissiveTexCoord}`;
        let emissiveUvs = primitive.attributes[emissiveUvSemantic] === undefined
          ? null : accessorValues(gltf, bin, primitive.attributes[emissiveUvSemantic]);
        if (!emissiveUvs) emissiveUvs = uvs;
        const emissiveFilename = `primitive_${nodeIndex}_${primitiveIndex}_emissive.r3d`;
        writeR3d(path.join(outputDir, emissiveFilename), positions, normals, emissiveUvs, indices);
        primitives.push({node: nodeIndex, kind: 'EMISSIVE', filename: emissiveFilename, material: materialIndex});
      }
    }
  }

  const channels = [];
  let duration = 0;
  for (const animation of gltf.animations || []) {
    for (const channel of animation.channels) {
      const sampler = animation.samplers[channel.sampler];
      const times = accessorValues(gltf, bin, sampler.input).map(v => v[0]);
      if (!times.length) continue;
      const values = accessorValues(gltf, bin, sampler.output);
      if ((sampler.interpolation || 'LINEAR') === 'CUBICSPLINE')
        throw new Error(`${sourceFile}: cubic spline animation is not currently supported`);
      if (values.length !== times.length)
        throw new Error(`${sourceFile}: animation sampler output count does not match input`);
      const property = channel.target.path;
      const width = values[0].length;
      const first = values[0], last = values[values.length - 1];
      let close = false;
      if (property === 'rotation') {
        const dot = Math.abs(first.reduce((sum, value, i) => sum + value * last[i], 0));
        close = dot >= 0.999;
      } else {
        const delta = Math.hypot(...first.map((value, i) => value - last[i]));
        const magnitude = Math.max(1, Math.hypot(...first), Math.hypot(...last));
        close = delta <= magnitude * 0.001;
      }
      const start = times[0], end = times[times.length - 1];
      const durationSeconds = Math.max(end, duration);
      duration = durationSeconds;
      channels.push({node: channel.target.node, property, interpolation: sampler.interpolation || 'LINEAR',
        mode: close ? 'LOOP' : 'PINGPONG', start, end,
        period: end - start + (times.length > 1 ? times[1] - times[0] : 0), width, times, values});
    }
  }

  const hasAnimatedBodyRotation = channels.some(channel => channel.property === 'rotation' &&
    /planet|mars/i.test(gltf.nodes[channel.node]?.name || ''));
  const lines = ['PILOTPLANET 1', `ID ${pilot}`, `CENTER ${center.map(formatFloat).join(' ')}`,
    `FIT ${formatFloat(fit)}`, `SOURCESPIN ${hasAnimatedBodyRotation ? 1 : 0}`];
  lines.push(`NODECOUNT ${gltf.nodes.length}`);
  gltf.nodes.forEach((node, index) => {
    const trs = nodeTrs(node);
    lines.push(`NODE ${index} ${parentIndices[index]} ${trs.t.map(formatFloat).join(' ')} ${trs.r.map(formatFloat).join(' ')} ${trs.s.map(formatFloat).join(' ')}`);
  });
  lines.push(`MATERIALCOUNT ${materials.length}`);
  for (const material of materials) {
    const fields = [material.index, material.baseImage, material.emissiveImage, material.normalImage,
      material.metallicImage, material.occlusionImage, ...material.color.map(formatFloat),
      ...material.emissiveColor.map(formatFloat), material.alphaMode, formatFloat(material.alphaCutoff),
      material.doubleSided ? 1 : 0, formatFloat(material.metallic), formatFloat(material.roughness),
      formatFloat(material.emissiveStrength)];
    lines.push(`MATERIAL ${fields.join(' ')}`);
  }
  lines.push(`PRIMITIVECOUNT ${primitives.length}`);
  for (const primitive of primitives)
    lines.push(`PRIMITIVE ${primitive.node} ${primitive.kind} ${primitive.filename} ${primitive.material}`);
  lines.push(`CHANNELCOUNT ${channels.length}`);
  for (const channel of channels) {
    lines.push(`CHANNEL ${channel.node} ${channel.property} ${channel.interpolation} ${channel.mode} ${channel.start} ${channel.end} ${channel.period} ${channel.width} ${channel.times.length}`);
    for (let i = 0; i < channel.times.length; ++i)
      lines.push(`KEY ${formatFloat(channel.times[i])} ${channel.values[i].map(formatFloat).join(' ')}`);
  }
  lines.push('END');
fs.writeFileSync(path.join(outputDir, `${pilot}.planet`), lines.join('\n') + '\n');
  return {pilot, sourceFile, title: gltf.asset?.extras?.title || path.basename(sourceFile),
    author: gltf.asset?.extras?.author || 'unknown', license: gltf.asset?.extras?.license || 'unknown',
    source: gltf.asset?.extras?.source || 'unknown', size: fs.statSync(sourcePath).size,
    vertices: (gltf.meshes || []).reduce((sum, mesh) => sum + mesh.primitives.reduce((s, p) => s + accessorValues(gltf, bin, p.attributes.POSITION).length, 0), 0),
    primitives: primitives.length, images: imagePaths.length, channels: channels.length};
}

fs.mkdirSync(outputRoot, {recursive: true});
const report = pilots.map(([pilot, file]) => emitPlanet(pilot, file));
const notice = [
  assetKind === 'vehicles' ? '# Pilot vehicle preview assets' : '# Pilot planet model assets',
  '',
  `Converted for the native Motor Rock R3D renderer from local GLB references in \`References/${assetKind}\`. Source GLBs are not copied or modified.`,
  'Geometry, node transforms and embedded images are retained in generated R3D resources and `.planet` scene manifests. Vehicle preview GLBs are decimated copies for the in-menu display.',
  assetKind === 'vehicles' ? 'Only pilots with matching vehicle GLB references are included.' : 'The built-in `various_planets.glb` collection and Rox Z-7 are intentionally excluded.',
  '',
  ...report.flatMap(item => [
  `## ${item.pilot}`,
    `- Asset: ${item.title} (${item.sourceFile})`,
    `- Author: ${item.author}`,
    `- License: ${item.license}`,
    `- Source: ${item.source}`,
    `- Converted vertices: ${item.vertices}; primitives: ${item.primitives}; embedded images: ${item.images}; animation channels: ${item.channels}`,
    ''
  ])
].join('\n');
fs.writeFileSync(path.join(outputRoot, 'README.md'), notice);
for (const item of report) console.log(`${item.pilot}: ${item.vertices} vertices, ${item.primitives} primitives, ${item.images} textures, ${item.channels} animation channels`);
