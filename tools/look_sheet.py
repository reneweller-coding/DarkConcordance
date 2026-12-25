"""Pictures of a place on one sheet: the autopilot plays it, one picture after so many seconds each. Three games at a
time, below normal priority, muted.

    python tools/look_sheet.py OUT.png LEVEL[:SEED] ... [--warm 4,20,45] [--zoom 1.0] [--hero corvin] [--quality high]
                               [--size 1280x800] [--cols 3] [--rooms N]
"""
import argparse
import concurrent.futures
import os
import queue
import re
import shutil
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
a = argparse.ArgumentParser()
a.add_argument("out")
a.add_argument("levels", nargs="+")
a.add_argument("--warm", default="4,20,45")
a.add_argument("--zoom", default="1.0")
a.add_argument("--hero", default="corvin")
a.add_argument("--quality", default="high")
a.add_argument("--size", default="1280x800")
a.add_argument("--cols", type=int, default=3)
a.add_argument("--extra", default="")
a.add_argument("--spots", default="", help="instead: the hero set to these places, x,z;x,z ... (m)")
a.add_argument("--rooms", type=int, default=0, help="instead of the autopilot's way: the hero set into so many rooms")
a.add_argument("--roles", default="", help="with --rooms: only the rooms of these roles, a,b,c")
o = a.parse_args()
work = os.path.join(ROOT, "work", "look_sheet")
slots = queue.Queue()
for i in range(3):
    d = os.path.join(work, "r%d" % i)
    os.makedirs(d, exist_ok=True)
    shutil.copy2(os.path.join(ROOT, "bin", "msvc", "SpaceOpera.exe"), d)
    slots.put(d)
w, h = o.size.split("x")


def still(name):
    """In a room: two seconds of a fight; where nobody fights the hero stays put, until the look at the sky is over."""
    text = open(os.path.join(ROOT, "assets", "levels", name.replace(".txt", "") + ".txt"), encoding="utf-8").read()
    if not re.search(r"(?m)^peaceful\s+1", text):
        return ["--autoplay", "--warm", "2"]
    vista = re.search(r"(?m)^vista\s+(\d+)", text)
    film = re.search(r"(?m)^film\s+(\S+)", text)   # seen already, else it covers the room
    card = 14 if re.search(r"(?m)^intro\s", text) else 0   # the opening card goes by itself
    return ["--warm", str(8 + card + (int(vista[1]) + 12 if vista else 0))] + (["--flags", "film." + film[1]] if film else [])


def shot(job):
    level, warm = job
    name, _, seed = level.partition(":")
    at = warm.partition("@")[2]
    d = slots.get()
    out = os.path.join(work, "%s_%s_%s.png" % (os.path.basename(name), seed or "22", re.sub(r"\W", "_", warm)))
    if os.path.exists(out):
        os.remove(out)
    try:
        subprocess.run([os.path.join(d, "SpaceOpera.exe"), "--level", name if name.endswith(".txt") else name + ".txt",
                        "--seed", seed or "22", "--herolevel", "20",
                        *(["--at", at, "--face", "200"] + still(name) if at else ["--autoplay", "--loot", "12", "--warm", warm]),
                        "--hero", o.hero, "--shot", out, "--w", w, "--h", h, "--quality", o.quality, "--zoom", o.zoom,
                        "--mute"] + o.extra.split(), cwd=d, timeout=120, creationflags=0x08004000,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        log = open(os.path.join(d, "spaceopera.log"), encoding="utf-8", errors="replace").read()
        note = " | ".join(m for m in re.findall(r"(?:SETS|DRESS: \d).*", log))
    except subprocess.TimeoutExpired:
        note = "TIMEOUT"
    finally:
        slots.put(d)
    return level, warm, out, note


jobs = [(lv, wm) for lv in o.levels for wm in o.warm.split(",")]
if o.spots:
    jobs = [(lv, "@" + s) for lv in o.levels for s in o.spots.split(";")]
elif o.rooms:
    jobs = []
    for lv in o.levels:
        logs = [os.path.join(work, "r%d" % i, "spaceopera.log") for i in range(3)]
        for f in logs:
            if os.path.exists(f):
                os.remove(f)
        shot((lv, "1"))
        text = "".join(open(f, encoding="utf-8", errors="replace").read() for f in logs if os.path.exists(f))
        rooms = re.findall(r"ROOM: (\w+) (\d+) (\S+)", text)
        jobs += [(lv, "%s@%s" % (role, at)) for role, cells, at in
                 [x for x in rooms if not o.roles or x[0] in o.roles.split(",")][:o.rooms]]
        if not rooms:   # one hall without a part: from where the hero starts
            grid = open(os.path.join(ROOT, "assets", "levels", lv.split(":")[0].replace(".txt", "") + ".txt"), encoding="utf-8").read().split("[map]")[-1].strip().splitlines()
            jobs += [(lv, "start@%d,%d" % (row.index("P") * 2 + 1, r * 2 + 1)) for r, row in enumerate(grid) if row.startswith("#") and "P" in row][:1]
with concurrent.futures.ThreadPoolExecutor(3) as pool:
    done = list(pool.map(shot, jobs))
seen = set()
tw, th = 1920 // o.cols, 1920 * int(h) // int(w) // o.cols
rows = (len(done) + o.cols - 1) // o.cols
sheet = Image.new("RGB", (tw * o.cols, th * rows))
draw = ImageDraw.Draw(sheet)
font = ImageFont.truetype("C:/Windows/Fonts/segoeuib.ttf", 18)
for i, (level, warm, out, note) in enumerate(done):
    if level not in seen:
        seen.add(level)
        print(level, note)
    x, y = (i % o.cols) * tw, (i // o.cols) * th
    if os.path.exists(out):
        sheet.paste(Image.open(out).convert("RGB").resize((tw, th), Image.LANCZOS), (x, y))
    draw.text((x + 8, y + 4), warm if "@" in warm else "%s  %s s" % (level, warm), font=font, fill=(255, 230, 120))
os.makedirs(os.path.dirname(os.path.abspath(o.out)), exist_ok=True)
sheet.save(o.out)
print("wrote", o.out, sheet.size)
