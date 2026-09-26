#!/usr/bin/env python3
"""
Regenerate eyeq_firmware/dashboard.h from dashboard.html.

Edit dashboard.html (you can open it straight in a browser to test — it falls
back to simulation mode), then run:

    python3 build_dashboard_header.py

and re-flash the ESP32 so it serves the updated page.
"""
import pathlib, sys

HERE = pathlib.Path(__file__).parent
SRC  = HERE / "dashboard.html"
DST  = HERE / "eyeq_firmware" / "dashboard.h"
DELIM = "EYEQHTML"

html = SRC.read_text(encoding="utf-8")

if f'){DELIM}"' in html:
    sys.exit(f"HTML contains the raw-string delimiter ){DELIM}\" — pick another one.")

DST.parent.mkdir(parents=True, exist_ok=True)
DST.write_text(
    "// AUTO-GENERATED from dashboard.html by build_dashboard_header.py — do not edit by hand.\n"
    "#pragma once\n#include <pgmspace.h>\n\n"
    f'const char DASHBOARD_HTML[] PROGMEM = R"{DELIM}(\n{html}){DELIM}";\n',
    encoding="utf-8",
)
print(f"wrote {DST}  ({len(html.encode('utf-8')) / 1024:.1f} KB of HTML)")
