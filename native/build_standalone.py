"""Windows x64, Python 3.11+ and Zig 0.13. No SDK runtime or game required."""
from pathlib import Path
import os, shutil, subprocess, sys, tempfile, hashlib, zipfile

base = Path(__file__).resolve().parent
os.chdir(base)
os.environ["PYTHONUTF8"] = "1"
out = base / "out"
subprocess.run([sys.executable, "prepare.py"], check=True)
cc = [os.environ.get("ZIG", "zig"), "cc", "-target", "x86_64-windows-gnu",
      "-O2", "-Wall", "-Wextra", "-Werror", "-s", "-Iout"]
dll = "Leonida-A2.dll"
host = "test-standalone.exe"
with tempfile.TemporaryDirectory(dir=out, prefix="test-") as tmp:
    stage = Path(tmp)
    for src, name, args in [("standalone/Leonida.c", dll, ["-shared"]),
                            ("tests/test_standalone.c", host, [])]:
        subprocess.run([*cc, *args, src, "-o", str(stage/name), "-luser32", "-lgdi32"], check=True)
    try:
        subprocess.run([str(stage/host)], cwd=stage, check=True, timeout=30)
    except subprocess.SubprocessError:
        shutil.copyfile(stage/dll, out/"failed-build.dll")
        raise
    finally:
        if (stage/"surface.bgra").exists():
            shutil.copyfile(stage/"surface.bgra", out/"surface.bgra")
    os.replace(stage/dll, out/dll)
digest = hashlib.sha256((out/dll).read_bytes()).hexdigest()
print(dll, digest)
with zipfile.ZipFile(out/"Leonida-A2-Win64.zip", "w", zipfile.ZIP_DEFLATED) as package:
    package.write(out/dll, dll)
    package.writestr("SHA256.txt", f"{digest}  {dll}\n")
    package.write(base/"standalone"/"README.md", "GUIDE.md")
    for path in (base/"standalone"/"GTAVIMap-LICENSE.txt",
                 base.parent/"v03"/"Kerosene-LICENSE", base.parent/"v03"/"VISE-LICENSE"):
        package.write(path, "licences/"+path.name)
