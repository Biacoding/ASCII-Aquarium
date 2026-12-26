"""Run the same sketch and renderer as Preview.cmd, without opening a window."""
import subprocess
import tempfile
from pathlib import Path

from run import CACHE, prepare, compile_sketch

prepare()
with tempfile.TemporaryDirectory(dir=CACHE) as folder:
    exe = Path(folder) / "check.exe"
    log = Path(folder) / "compile.log"
    if compile_sketch(exe, log, "preview/check.cpp").wait():
        raise SystemExit(log.read_text(errors="replace"))
    subprocess.run([exe], check=True)
