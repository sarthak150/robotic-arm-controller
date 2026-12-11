"""Copies index.html into firmware/arm_controller/page.h so the ESP32 can serve the
same website over Wi-Fi. Run after changing index.html:  python3 tools/make_page_h.py"""
from pathlib import Path
root = Path(__file__).resolve().parent.parent
html = (root / "index.html").read_text(encoding="utf-8")
assert ')rawliteral"' not in html
out = root / "firmware" / "arm_controller" / "page.h"
out.write_text("// Generated from index.html by tools/make_page_h.py - do not edit by hand.\n"
               "#pragma once\nconst char PAGE_HTML[] PROGMEM = R\"rawliteral(" + html + ")rawliteral\";\n",
               encoding="utf-8")
print("wrote", out, len(html), "bytes")
