"""Update only the four visual wheel references within an isolated Axel runtime."""
from pathlib import Path
import hashlib
import json
import re
import sys
import os
import tempfile
import argparse
import xml.etree.ElementTree as ET

parser = argparse.ArgumentParser(description="Check or update only the four Axel mesh links in a specified runtime.")
parser.add_argument("runtime", type=Path, help="directory containing db.xml and Data/Car")
parser.add_argument("--apply", action="store_true", help="write only the four verified legacy mesh references")
args = parser.parse_args()
root = args.runtime.resolve(strict=True)
PATH = (root / "db.xml").resolve(strict=True)
if PATH.parent != root or PATH.name != "db.xml":
    parser.error("db.xml must resolve inside the requested runtime")
raw = PATH.read_bytes()
match = list(re.finditer(rb'<axel\s+type="gotRockCar">.*?</axel>', raw, re.S))
assert len(match) == 1
axel = match[0].group()
old = b'Car\\axelWheel.r3d'
names = [b'Car\\axelWheelFront.r3d', b'Car\\axelWheelFrontRight.r3d',
         b'Car\\axelWheelRear.r3d', b'Car\\axelWheelRearRight.r3d']
legacy = axel.count(old)
known = [axel.count(n) for n in names]
if legacy == 4 and known == [0,0,0,0]:
 replacement = iter(names)
 new = re.sub(re.escape(old), lambda _: next(replacement), axel)
elif legacy == 0 and known == [1,1,1,1]:
 new = axel
else:
 raise ValueError("Mixed or unexpected Axel wheel layout; db.xml unchanged")
assert sum(new.count(n) for n in names) == 4
lo, hi = match[0].span()
full = raw[:lo] + new + raw[hi:]
xml = ET.fromstring(full)
entry = next(x for x in xml.iter('axel') if x.get('type') == 'gotRockCar')
wheels = entry.findall('./wheels/items/*')
assert len(wheels) == 4
refs = [w.find('./grActor/nodes/items/item0/mesh').get('item') for w in wheels]
assert refs == [n.decode() for n in names]
for ref in refs:
 assert (PATH.parent/'Data'/ref.replace('\\','/')).is_file()
if legacy == 4 and args.apply:
 assert re.sub(rb'Car\\axelWheel(?:Front(?:Right)?|Rear(?:Right)?)\.r3d', lambda _: old, new) == axel
 fd, temp = tempfile.mkstemp(prefix="db-axel-", suffix=".tmp", dir=PATH.parent)
 try:
  with os.fdopen(fd, "wb") as stream:
   stream.write(full)
  os.replace(temp, PATH)
 finally:
  if os.path.exists(temp):
   os.unlink(temp)
assert PATH.read_bytes() == (full if args.apply else raw)
print(json.dumps({"wheel_refs":refs,"all_other_xml_unchanged":True,"legacy_upgrade_needed":raw!=full,"changed":args.apply and raw!=full,"origin":hashlib.sha256(raw).hexdigest(),"candidate":hashlib.sha256(full).hexdigest()}))
