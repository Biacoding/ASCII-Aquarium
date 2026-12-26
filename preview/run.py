"""Compile the CYD sketch for Windows and feed its frames to Tk."""
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time
import tkinter as tk

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / ".preview"
TFT = ROOT / ".pio/libdeps/cyd/TFT_eSPI"
WIDTH, HEIGHT = 320, 240
PPM = b"P6\n320 240\n255\n"
PYTHON = ROOT / ".venv/Scripts/python.exe"


def prepare():
    CACHE.mkdir(exist_ok=True)
    for name in "Arduino FS SPI Preferences SD TFT_eSPI WiFi XPT2046_Touchscreen".split():
        (CACHE / (name + ".h")).write_text("#pragma once\n")
    (CACHE / "cstring").write_text("#include <string.h>\n")
    header = (TFT / "TFT_eSPI.h").read_text(encoding="utf-8")
    colors = re.findall(r"^#define TFT_\w+\s+0x\w+", header, re.MULTILINE)
    (CACHE / "colors.h").write_text("\n".join(colors) + "\n")
    os.environ["ZIG_GLOBAL_CACHE_DIR"] = str(CACHE / "cache")
    os.environ["ZIG_LOCAL_CACHE_DIR"] = str(CACHE / "local")


def signature():
    files = [ROOT / "User_Setup.h", ROOT / "ASCII_Aquarium_CYD/ASCII_Aquarium_CYD_2.39.ino"]
    for folder in ("src", "include", "preview"):
        files.extend(p for p in (ROOT / folder).rglob("*")
                     if p.suffix in {".cpp", ".h", ".hpp", ".c", ".ino"})
    return tuple((p, p.stat().st_mtime_ns if p.exists() else 0) for p in sorted(files))


def compile_sketch(target, log, entry="preview/desktop.cpp"):
    sources = [str(p) for p in (ROOT / "src").rglob("*.cpp") if p.name != "main.cpp"]
    args = [str(PYTHON), "-m", "ziglang", "c++", "-std=c++17", "-nostdlib++",
            "-fno-exceptions", "-fno-threadsafe-statics", "-O2", "-I.preview",
            "-Iinclude", "-Isrc", "-I" + str(TFT), entry,
            *sources, "-o", str(target)]
    with log.open("wb") as output:
        return subprocess.Popen(args, cwd=ROOT, stdout=output, stderr=subprocess.STDOUT,
                                creationflags=subprocess.CREATE_NO_WINDOW)


class Preview:
    def __init__(self, root, folder):
        self.root = root
        self.folder = folder
        self.log = folder / "compiler.txt"
        self.build = self.engine = None
        self.slot = 0
        self.pending = None
        self.changed = 0
        self.snapshot = None
        self.scale = 3 if root.winfo_screenheight() >= 900 else 2
        self.last = time.monotonic()
        root.title("赛博鱼缸  ·  CYD 320 × 240")
        root.configure(bg="#101923")
        root.resizable(False, False)
        self.screen = tk.Canvas(root, bg="black", highlightthickness=0,
                                width=WIDTH*self.scale, height=HEIGHT*self.scale)
        self.screen.pack()
        self.item = self.screen.create_image(0, 0, anchor="nw")
        self.screen.bind("<Button-1>", self.tap)
        bar = tk.Frame(root, bg="#101923")
        bar.pack(fill="x", padx=12, pady=9)
        self.status = tk.Label(bar, bg="#101923", fg="#73ead1", font=("Microsoft YaHei UI", 10))
        self.status.pack(side="left")
        tk.Label(bar, text="点击投食   ·   左上角菜单   ·   F5 重载",
                 bg="#101923", fg="#c2ced9", font=("Microsoft YaHei UI", 10)).pack(side="right")
        self.errors = tk.Text(root, height=6, width=70, wrap="word", bg="#241820",
                              fg="#ffb8ab", font=("Consolas", 10), relief="flat")
        root.bind("<F5>", lambda event: self.reload())
        root.protocol("WM_DELETE_WINDOW", self.close)
        self.watch()
        self.frame()

    def tap(self, event):
        self.pending = event.x // self.scale, event.y // self.scale

    def reload(self):
        self.snapshot = None

    def error(self, message):
        self.status.config(text="预览出错 · 保存后重试", fg="#ffb8ab")
        self.errors.delete("1.0", "end")
        self.errors.insert("end", message)
        self.errors.pack(fill="x")

    def watch(self):
        now = time.monotonic()
        current = signature()
        if current != self.snapshot:
            self.snapshot = current
            self.changed = now + 0.3
        if self.build and self.build.poll() is not None:
            if self.build.returncode:
                self.error(self.log.read_text(encoding="utf-8", errors="replace"))
            else:
                self.stop_engine()
                self.engine = subprocess.Popen([str(self.target)], cwd=ROOT,
                    stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                    creationflags=subprocess.CREATE_NO_WINDOW)
                self.slot ^= 1
                self.errors.pack_forget()
                self.status.config(text="运行中 · 保存自动重编译", fg="#73ead1")
            self.build = None
        if self.changed and now >= self.changed and not self.build:
            self.changed = 0
            self.target = self.folder / f"tank{self.slot}.exe"
            self.status.config(text="正在编译…", fg="#ffd18c")
            self.build = compile_sketch(self.target, self.log)
        self.root.after(180, self.watch)

    def frame(self):
        now = time.monotonic()
        if self.engine:
            x, y = self.pending or (-1, 0)
            self.pending = None
            dt = max(1, round((now-self.last)*1000))
            try:
                self.engine.stdin.write(f"{dt} {x} {y}\n".encode())
                self.engine.stdin.flush()
                pixels = self.engine.stdout.read(WIDTH*HEIGHT*3)
                if len(pixels) != WIDTH*HEIGHT*3:
                    raise EOFError("画面进程已退出")
                self.image = tk.PhotoImage(data=PPM+pixels, format="ppm").zoom(self.scale)
                self.screen.itemconfigure(self.item, image=self.image)
            except (OSError, EOFError) as exc:
                self.stop_engine()
                self.error(str(exc))
        self.last = now
        self.root.after(max(1, 33-int((time.monotonic()-now)*1000)), self.frame)

    def stop_engine(self):
        if self.engine:
            self.engine.terminate()
            self.engine.wait()
            self.engine = None

    def close(self):
        self.stop_engine()
        if self.build:
            self.build.wait()
        self.root.destroy()


if __name__ == "__main__":
    prepare()
    with tempfile.TemporaryDirectory(dir=CACHE) as folder:
        window = tk.Tk()
        preview = Preview(window, Path(folder))
        window.mainloop()
