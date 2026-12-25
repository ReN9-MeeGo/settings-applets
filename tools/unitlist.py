"""Unit names in link order, for target.mk."""
import json, os
if os.path.exists("data/units.json"): print(*json.load(open("data/units.json")))
