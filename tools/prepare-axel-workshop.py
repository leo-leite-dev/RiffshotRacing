from argparse import ArgumentParser
from pathlib import Path
import os
import re
import tempfile
import xml.etree.ElementTree as ET

parser = ArgumentParser(description="Check or restore only the four reviewed Axel workshop entries.")
parser.add_argument("runtime", type=Path, help="local directory containing workshop.xml")
parser.add_argument("--apply", action="store_true")
args = parser.parse_args()
root = args.runtime.resolve(strict=True)
target = (root / "workshop.xml").resolve(strict=True)
if target.parent != root or target.name != "workshop.xml":
    parser.error("workshop.xml must resolve inside the requested runtime")
asset = Path(__file__).resolve().parent.parent / "assets/runtime/axel/db/axel-workshop.xml"
slots = ("wheel1", "truba1", "engine1", "armor1")
approved = ET.parse(asset).getroot()
if [child.tag for child in approved] != list(slots):
    raise ValueError("unexpected Axel overlay slots")
original = target.read_bytes()
full = original
tree = ET.fromstring(original)
planned = {}
present = []
def meaningful(element):
    return ET.canonicalize(ET.tostring(element), strip_text=True)
for slot in slots:
    entries = tree.findall(f"./workshop/{slot}/item/carFuncMap")
    if len(entries) != 1:
        raise ValueError(f"expected a single map for {slot}; no data written")
    expected = approved.find(f"./{slot}/axel")
    if expected is None or expected.findtext("car") != r"world\db\root\ctCar\axel":
        raise ValueError(f"invalid Axel definition for {slot}")
    have = entries[0].findall("axel")
    if len(have) > 1 or (have and meaningful(have[0]) != meaningful(expected)):
        raise ValueError(f"unexpected Axel definition for {slot}; no data written")
    present.append(bool(have))
    label = slot.encode("ascii")
    blocks = list(re.finditer(rb"<" + label + rb">.*?</" + label + rb">", original, re.S))
    if len(blocks) != 1 or blocks[0].group().count(b"</carFuncMap>") != 1:
        raise ValueError(f"ambiguous XML boundary for {slot}")
    needle = b"</carFuncMap>"
    planned[slot] = (blocks[0].span(), ET.tostring(expected, encoding="utf-8").strip())
if any(present) and not all(present):
    raise ValueError("mixed Axel workshop data; no data written")
if not any(present):
    for slot in reversed(slots):
        (start, end), entry = planned[slot]
        old = original[start:end]
        new = old.replace(needle, entry + needle, 1)
        full = full[:start] + new + full[end:]
    after = ET.fromstring(full)
    for slot in slots:
        parent = after.find(f"./workshop/{slot}/item/carFuncMap")
        element = parent.find("axel")
        if element is None or meaningful(element) != meaningful(approved.find(f"./{slot}/axel")):
            raise ValueError("postcondition failed")
        parent.remove(element)
    if meaningful(after) != meaningful(tree):
        raise ValueError("another record would change; no data written")
    if args.apply:
        if target.read_bytes() != original:
            raise RuntimeError("workshop.xml changed during validation")
        fd, temp = tempfile.mkstemp(prefix="workshop-axel-", suffix=".tmp", dir=root)
        try:
            with os.fdopen(fd, "wb") as f:
                f.write(full)
            os.replace(temp, target)
        finally:
            if os.path.exists(temp):
                os.unlink(temp)
print(f"Axel slots: {', '.join(slots)}; update_needed={not all(present)}; changed={args.apply and full != original}")
