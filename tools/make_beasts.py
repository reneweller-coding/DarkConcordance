r"""The creatures' and machines' own voices: every kind has a sound when it wakes, when it strikes, when it is hurt and
when it dies. What they are: tools/beasts.json. Painted by Stable Audio Open 1.0 (local, tools/make_cries_gen.py on the
GPU), several candidates each; this tool cuts every one to its event, asks CLAP (local, on the CPU) whether it sounds
like what was asked for and not like speech or music, and writes the best, all equally loud.

    python tools/make_beasts.py tasks                       work/beasts/tasks.json
    python G:\Tools\Games\gpu_card.py run --label "beasts" --below-normal -- \
        G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools/make_cries_gen.py work/beasts/tasks.json
    G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools/make_beasts.py pick
        assets/sound/foes/<kind>_<wake|strike|pain|death>_<n>.ogg, work/beasts/report.txt, work/beasts/listen.wav

work/beasts/no.json lists candidates a listener struck out: ["louse_wake/40001", ...].
"""
import glob
import json
import os
import sys

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from make_cries import envelope, level  # noqa: E402

WORK = os.path.join(ROOT, "work", "beasts")
OUT = os.path.join(ROOT, "assets", "sound", "foes")
WHEN = ("wake", "strike", "pain", "death")
SECONDS = {"wake": 1.8, "strike": 1.5, "pain": 1.1, "death": 2.6}   # painted
LONGEST = {"wake": 1.4, "strike": 1.1, "pain": 0.7, "death": 2.2}   # kept
KEEP = {"wake": 2, "strike": 2, "pain": 2, "death": 2}
TRIES = 5
TAIL = ", monster and machine sound effect for a video game, isolated, close, dry"
NOT = "music, melody, chords, drum beat, singing, words, talking, human speech, long reverb, low quality, background noise"
WRONG = ["a person talking", "music with a melody", "singing", "laughter", "a baby crying", "plain static noise", "silence",
         "a crowd cheering", "a cartoon sound"]


def spec():
    s = json.load(open(os.path.join(ROOT, "tools", "beasts.json"), encoding="utf-8"))
    return {k: v for k, v in s.items() if k != "_"}


def tasks():
    import zlib
    out = []
    for kind, words in spec().items():
        for when, what in zip(WHEN, words):
            name = kind + "_" + when
            seed = 40000 + zlib.crc32(name.encode()) % 50000   # a kind keeps its seeds whatever comes before it
            out.append({"name": name, "prompt": what[0].upper() + what[1:] + TAIL, "negative": NOT, "seconds": SECONDS[when],
                        "seeds": [seed + i for i in range(TRIES)], "out": (WORK + "/raw/" + name).replace("\\", "/")})
    os.makedirs(WORK, exist_ok=True)
    json.dump(out, open(os.path.join(WORK, "tasks.json"), "w", encoding="utf-8"), indent=1)
    print(sum(len(t["seeds"]) for t in out), "candidates")


def cut(x, sr, when):
    """From where the loudest event rises to where it has died away, no longer than it may be."""
    e, n = envelope(x, sr)
    top = int(np.argmax(e))
    lo = top
    while lo > 0 and np.max(e[max(0, lo - 10):lo]) > -26.0:
        lo -= 1
    a = max(0, lo * n - int(0.004 * sr))
    b = min(len(x), a + int(LONGEST[when] * sr))
    if when in ("strike", "pain") and top * n > b:   # the blow itself comes late: begin nearer to it
        a = max(0, top * n - int(0.25 * sr))
        b = min(len(x), a + int(LONGEST[when] * sr))
    y = x[a:b].copy()
    f = min(len(y) // 2, int((0.5 if when == "death" else 0.18) * sr))
    y[:int(0.003 * sr)] *= np.linspace(0, 1, int(0.003 * sr))
    y[-f:] *= np.linspace(1, 0, f) ** 1.4
    return y


def heard(clips, said):
    """CLAP: how near each clip (name, samples at 44.1 kHz) is to its own words, and to the nearest wrong ones."""
    os.environ.setdefault("HF_HUB_OFFLINE", "1")
    import torch
    from scipy.signal import resample_poly
    from transformers import ClapModel, ClapProcessor
    torch.set_num_threads(4)
    name = "laion/clap-htsat-unfused"
    model, proc = ClapModel.from_pretrained(name).eval(), ClapProcessor.from_pretrained(name)

    def unit(v):
        v = v if torch.is_tensor(v) else v.pooler_output
        return (v / v.norm(dim=-1, keepdim=True)).numpy()
    with torch.inference_mode():
        def words(texts):
            return unit(model.get_text_features(**proc(text=texts, return_tensors="pt", padding=True)))
        names = sorted(said)
        mine = dict(zip(names, words([said[n] for n in names])))
        wrong, out = words(["This is a sound of " + w for w in WRONG]), []
        for i in range(0, len(clips), 16):
            part = [resample_poly(c[1], 160, 147).astype(np.float32) for c in clips[i:i + 16]]
            for v, c in zip(unit(model.get_audio_features(**proc(audio=part, sampling_rate=48000, return_tensors="pt"))),
                            clips[i:i + 16]):
                w = wrong @ v
                out.append((float(mine[c[0]] @ v), float(np.max(w)), WRONG[int(np.argmax(w))]))
    return out


def pick():
    import soundfile as sf
    from make_audio import encode
    path = os.path.join(WORK, "no.json")
    no = set(json.load(open(path, encoding="utf-8"))) if os.path.exists(path) else set()
    said = {k + "_" + w: t for k, v in spec().items() for w, t in zip(WHEN, v)}
    clips, files, report, listen = [], [], [], []
    for f in sorted(glob.glob(os.path.join(WORK, "raw", "*", "*.wav"))):
        name = os.path.basename(os.path.dirname(f))
        if name not in said or name + "/" + os.path.basename(f)[:-4] in no:
            continue
        x, sr = sf.read(f)
        x = x.mean(axis=1) if x.ndim > 1 else x
        if np.max(np.abs(x)) > 1e-3:
            clips.append((name, cut(x, sr, name.rsplit("_", 1)[1])))
            files.append(os.path.basename(f)[:-4])
    # (What has been listened to with these words before need not be again.)
    path = os.path.join(WORK, "scores.json")
    known = json.load(open(path, encoding="utf-8")) if os.path.exists(path) else {}
    keys = ["%s/%s|%s" % (c[0], f, said[c[0]]) for c, f in zip(clips, files)]
    new = [i for i, k in enumerate(keys) if k not in known]
    if new:
        known.update(zip([keys[i] for i in new], heard([clips[i] for i in new], said)))
        json.dump(known, open(path, "w", encoding="utf-8"), indent=0)
    score = [known[k] for k in keys]
    os.makedirs(OUT, exist_ok=True)
    for old in glob.glob(os.path.join(OUT, "*.ogg")):
        os.remove(old)
    for name in said:
        when = name.rsplit("_", 1)[1]
        rank = sorted((i for i in range(len(clips)) if clips[i][0] == name),
                      key=lambda i: -(score[i][0] - max(0.0, score[i][1] - 0.15)))
        # (The first one always, a second only if it is one, and rather that than a cartoon's.)
        fit = [score[i][0] >= max(0.2, score[i][1]) for i in rank]
        rank = [i for n, i in enumerate(rank) if n == 0 or fit[n]] + [i for n, i in enumerate(rank) if n and not fit[n]]
        count = min(KEEP[when], max(1, sum(fit)))
        for n, i in enumerate(rank, 1):
            report.append("%s %-18s %s  own %.2f  wrong %.2f (%s)  %.2f s" % (
                "*" if n <= count else " ", name, files[i], *score[i], len(clips[i][1]) / 44100))
            if n <= count:
                y = level(clips[i][1], 44100, "death" if when == "death" else "pain")
                encode(y[:, None], 44100, os.path.join(OUT, "%s_%d.ogg" % (name, n)), 3)
                if n == 1:
                    listen += [y, np.zeros(int(0.3 * 44100))]
        if when == "death":
            listen.append(np.zeros(int(0.7 * 44100)))
    open(os.path.join(WORK, "report.txt"), "w", encoding="utf-8").write("\n".join(report) + "\n")
    sf.write(os.path.join(WORK, "listen.wav"), np.concatenate(listen), 44100)
    weak = [l for l in report if l.startswith("*") and float(l.split("own ")[1].split()[0]) < 0.25]
    print("%d kept, %d of them doubtful" % (len([l for l in report if l.startswith("*")]), len(weak)))
    print("\n".join(weak))


if __name__ == "__main__":
    {"tasks": tasks, "pick": pick}[sys.argv[1]]()
