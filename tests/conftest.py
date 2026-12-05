"""pytest setup: the tools and checks are scripts, not a package; put them on the path."""

import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
for d in ("tools", os.path.join("tools", "checks")):
    sys.path.insert(0, os.path.join(ROOT, d))
