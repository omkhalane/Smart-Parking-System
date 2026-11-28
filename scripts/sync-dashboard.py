from pathlib import Path
root = Path(__file__).resolve().parents[1]
html = (root / "index.html").read_text(encoding="utf-8")
assert html.count("const embedded=false;") == 1
html = html.replace("const embedded=false;", "const embedded=true;")
header = '#pragma once\n#include <Arduino.h>\nconst char DASHBOARD[] PROGMEM = R"PARKHTML(' + html + ')PARKHTML";\n'
(root / "firmware/SmartParking/dashboard.h").write_text(header, encoding="utf-8")
