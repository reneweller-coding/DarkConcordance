#!/usr/bin/env python3
"""Do the places hold together as buildings? Nobody walks through a stranger's bedroom to get to the pumps.

A room with one door (a flat, a cabin, a ward, an office, a store ...) is "closed": its role in assets/sets carries the
word at the end of its line. Such a room opens off a corridor, a lane or a hall; it never lies on the way:
  - in a plan (genroom lines) it stands after a "+" or a ":", never first in its line (but a place may begin in one);
  - in a drawn map nothing but itself is cut off when it is walled up.
A place where that is meant (a dream, containers coupled one behind the other) says why: a line "# passage: <reason>".

    python tools/plan_check.py            every place of this part; exit code 1 if one fails
"""
import glob
import os
import re
import sys
from collections import deque

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets")


def closed_roles():
    out = set()
    for f in glob.glob(os.path.join(ROOT, "sets", "*.txt")):
        for line in open(f, encoding="utf-8"):
            w = line.split()
            if len(w) > 5 and w[0] == "role" and w[-1] == "closed":
                out.add(w[1])
    return out


def drawn(text, closed):
    """The closed rooms of a drawn map that something else can only be reached through."""
    roles = [(list(map(int, m.group(1).split())), m.group(2))
             for m in re.finditer(r"^roomrole\s+(\d+\s+\d+\s+\d+\s+\d+)\s+\S+\s+(\S+)", text, re.M)]
    rows = re.search(r"^\[map\]\s*\n(.*?)(?=^\[|\Z)", text, re.M | re.S)
    if not roles or not rows:
        return []
    grid = [r for r in rows.group(1).splitlines() if r.strip()]
    walk = {(r, c) for r, row in enumerate(grid) for c, k in enumerate(row) if k not in "# "}
    starts = [p for p in walk if grid[p[0]][p[1]] == "P"]
    if not starts:
        return []

    def reach(without):
        todo, seen = deque(starts[:1]), set(starts[:1])
        while todo:
            r, c = todo.popleft()
            for q in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if q in walk and q not in seen and q not in without:
                    seen.add(q)
                    todo.append(q)
        return seen

    whole, bad = reach(set()), []
    for (r0, c0, r1, c1), role in roles:
        room = {(r, c) for r in range(r0, r1 + 1) for c in range(c0, c1 + 1)}
        if role not in closed or starts[0] in room:
            continue
        cut = whole - reach(room) - room
        # (Its own doorway and what little niche it has do not count.)
        if len(cut) > 6:
            bad.append("%s cuts off %d cells" % (role, len(cut)))
    return bad


def main():
    closed, failed, places = closed_roles(), 0, 0
    for f in sorted(glob.glob(os.path.join(ROOT, "levels", "*.txt"))):
        text = open(f, encoding="utf-8").read()
        if re.search(r"^# passage: \S", text, re.M):
            continue
        places += 1
        plan = re.findall(r"^genroom\s+(\S+)", text, re.M)
        bad = [r + " lies on the way" for r in plan[1:] if r in closed]
        bad += drawn(text, closed)
        if bad:
            failed += 1
            print("%s: %s" % (os.path.basename(f)[:-4], "; ".join(bad)))
    print("%d places, %d closed roles, %d with a room one should not have to walk through" % (places, len(closed), failed))
    return 1 if failed or not closed else 0


if __name__ == "__main__":
    sys.exit(main())
