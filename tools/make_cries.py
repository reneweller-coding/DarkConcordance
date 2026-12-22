r"""The cries of the human enemies: four voices (a young man, a rough one, a woman, a big one) in pain and dying, the wet
hit and the armoured body falling. Painted by Stable Audio Open 1.0 (local, tools/make_cries_gen.py on the GPU), several
candidates each; this tool cuts every one to its event, measures it, asks CLAP (local, on the CPU) whether it sounds
like what was asked for and not like speech, music, an animal or a machine, and writes the best, as from inside a
helmet, all equally loud.

    python tools/make_cries.py tasks                       work/cries/tasks.json
    python G:\Tools\Games\gpu_card.py run --label "cries" --below-normal -- \
        G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools/make_cries_gen.py work/cries/tasks.json
    G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools/make_cries.py pick
        assets/sound/cry_<a..d>_<pain|death>_<1..4>.ogg, sfx_flesh.ogg, sfx_body.ogg, work/cries/report.txt and
        work/cries/listen.wav (all of them one after the other)

work/cries/picks.json overrides the choice: {"pain_a": [21003, 21101], ...} (the seeds in that order).
"""
import glob
import json
import os
import sys

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
WORK = os.path.join(ROOT, "work", "cries")
OUT = os.path.join(ROOT, "assets", "sound")

TAIL = ", high quality sound effect, isolated, close microphone, dry"
NOT_VOICE = "music, melody, chords, drum beat, singing, words, talking, sentences, crowd, reverb, low quality, muffled, hiss"
NOT_FX = "music, melody, voice, speech, reverb, low quality, muffled, hiss"
VOICES = {"a": "young man", "b": "rough middle-aged man", "c": "woman", "d": "huge man with a deep voice"}
PITCH = {"a": (120, 620), "b": (80, 520), "c": (220, 1100), "d": (60, 400)}   # Hz, the median of the voiced part
TAKES = {"pain": 4, "death": 3}
LENGTH = {"pain": (0.18, 0.95), "death": (0.6, 2.3), "flesh": (0.08, 0.45), "body": (0.2, 1.1)}   # s
LOUD = {"pain": -15.0, "death": -13.0, "flesh": -17.0, "body": -16.0}   # the loudest 300 ms, K-weighted (dB)
PEAK = 10 ** (-1.5 / 20)

RIGHT = {"pain": ["a man grunting in pain", "a woman crying out in pain", "a short yell of pain"],
         "death": ["a person screaming in agony", "a death scream", "a man yelling in agony"],
         "flesh": ["a wet meaty impact", "a punch hitting flesh"], "body": ["a heavy thud", "an armoured body falling down"]}
WRONG = ["speech, a person talking", "music", "singing", "laughter", "a dog barking", "an animal growling", "a baby crying",
         "an engine", "static noise and hiss", "a crowd cheering", "a cough", "a sheep or goat bleating"]


def tasks():
    out = []

    def job(name, prompt, seconds, count, seed, negative=NOT_VOICE):
        out.append({"name": name, "prompt": prompt + TAIL, "negative": negative, "seconds": seconds,
                    "seeds": [seed + i for i in range(count)], "out": (WORK + "/raw/" + name).replace("\\", "/")})
    for i, (k, who) in enumerate(VOICES.items()):
        # (Asked for "a man screaming in agony" the model shrieks at 1200 Hz, a horror film's woman: the men yell
        # and roar instead, and the shriek is what they must not be.)
        s, man = 21000 + 1000 * i, k != "c"
        no = NOT_VOICE + (", woman, female voice, girl, child, high-pitched shriek" if man else ", man, male voice")
        sort = {"a": "male voice", "b": "hoarse low male voice", "c": "female voice", "d": "very deep bass male voice"}[k]
        job("pain_%s_1" % k, "A %s crying out in pain, one short hurt yell, aargh, %s" % (who, sort), 1.4, 8, s + 20, no)
        job("pain_%s_2" % k, "A %s grunting in pain after a punch in the stomach, one short groan, %s" % (who, sort), 1.4,
            8, s + 120, no)
        job("death_%s_1" % k, "A %s yelling aaargh in agony, one long hurt %s, %s" % (who, "roar" if man else "scream", sort),
            2.4, 10, s + 220, no)
        job("death_%s_2" % k, "A %s dying in a video game, one agonized yell that breaks off into a groan, %s" % (who, sort),
            2.6, 8, s + 320, no)
    job("flesh", "A bullet hitting flesh, one short wet meaty impact", 0.8, 10, 30000, NOT_FX)
    job("body", "An armoured body collapsing onto a metal deck, one heavy thud with a short clatter", 1.6, 8, 30200, NOT_FX)
    os.makedirs(WORK, exist_ok=True)
    json.dump(out, open(os.path.join(WORK, "tasks.json"), "w", encoding="utf-8"), indent=1)
    print(sum(len(t["seeds"]) for t in out), "candidates")


def envelope(x, sr, hop=0.005):
    n = int(hop * sr)
    e = np.sqrt(np.convolve(x ** 2, np.ones(2 * n) / (2 * n), "same")[::n] + 1e-14)
    return 20 * np.log10(e / e.max()), n


def cut(x, sr, kind):
    """The loudest event: from where it rises out of the quiet to where it has died away."""
    e, n = envelope(x, sr)
    top = int(np.argmax(e))
    lo, hi = top, top
    while lo > 0 and np.max(e[max(0, lo - 8):lo]) > -30.0:
        lo -= 1
    quiet = 22 if kind == "death" else 12
    while hi < len(e) - 1 and np.max(e[hi + 1:hi + 1 + quiet]) > -32.0:
        hi += 1
    a, b = max(0, lo * n - int(0.004 * sr)), min(len(x), (hi + 2) * n)
    b = min(b, a + int(LENGTH[kind][1] * sr))
    y = x[a:b].copy()
    f = min(len(y) // 3, int((0.18 if kind == "death" else 0.05) * sr))
    y[:int(0.002 * sr)] *= np.linspace(0, 1, int(0.002 * sr))
    y[-f:] *= np.linspace(1, 0, f) ** 1.5
    return y


def pitch(x, sr):
    """The voiced frames' median pitch (Hz) and their share: autocorrelation, 40 ms frames."""
    n, hop, found, frames = int(0.04 * sr), int(0.01 * sr), [], 0
    window = np.hanning(n)
    own = np.fft.irfft(np.abs(np.fft.rfft(window, 2 * n)) ** 2)[:n]
    lo, hi = int(sr / 1400), int(sr / 60)
    top = np.max(np.abs(x)) + 1e-9
    for i in range(0, len(x) - n, hop):
        f = x[i:i + n] * window
        if np.max(np.abs(f)) < 0.08 * top:
            continue
        frames += 1
        # (Without the window's own fall-off, which would make a harmonic pass for the pitch.)
        r = np.fft.irfft(np.abs(np.fft.rfft(f, 2 * n)) ** 2)[:hi] / own[:hi]
        peaks = lo + np.flatnonzero((r[lo:hi - 1] >= r[lo - 1:hi - 2]) & (r[lo:hi - 1] > r[lo + 1:hi]))
        if len(peaks) and np.max(r[peaks]) > 0.45 * r[0]:
            found.append(sr / peaks[np.argmax(r[peaks] > 0.92 * np.max(r[peaks]))])
    return (float(np.median(found)) if found else 0.0), len(found) / max(1, frames)


def helmet(x, sr):
    """As from inside a closed helmet: no rumble, the top taken down, a little driven."""
    from scipy.signal import butter, sosfilt
    y = sosfilt(butter(2, 150, "high", fs=sr, output="sos"), x)
    y = sosfilt(butter(1, 6500, "low", fs=sr, output="sos"), y)
    box = sosfilt(butter(1, [500, 1800], "band", fs=sr, output="sos"), y)   # the shell round the head
    y = y + 0.35 * box
    return np.tanh(1.6 * y / (np.max(np.abs(y)) + 1e-9)) / 1.6


def level(x, sr, kind):
    from make_audio import kweight
    k = kweight(x[:, None], sr)[:, 0]
    n = min(len(k), int(0.3 * sr))
    power = np.max(np.convolve(k ** 2, np.ones(n) / n, "valid"))
    y = x * 10 ** ((LOUD[kind] - (-0.691 + 10 * np.log10(power + 1e-12))) / 20)
    over = np.abs(y) > 0.7 * PEAK   # a soft ceiling
    y[over] = np.sign(y[over]) * PEAK * (0.7 + 0.3 * np.tanh((np.abs(y[over]) / PEAK - 0.7) / 0.3))
    return y


def clap(clips):
    """How much closer each clip (name, kind, samples at 44.1 kHz) is to what it should be than to anything else."""
    os.environ.setdefault("HF_HUB_OFFLINE", "1")
    import torch
    from scipy.signal import resample_poly
    from transformers import ClapModel, ClapProcessor
    torch.set_num_threads(6)
    name = "laion/clap-htsat-unfused"
    model, proc = ClapModel.from_pretrained(name).eval(), ClapProcessor.from_pretrained(name)

    def unit(v):
        v = v if torch.is_tensor(v) else v.pooler_output
        return (v / v.norm(dim=-1, keepdim=True)).numpy()
    with torch.inference_mode():
        def said(texts):
            return unit(model.get_text_features(**proc(text=["This is a sound of " + t for t in texts],
                                                       return_tensors="pt", padding=True)))
        wrong, right = said(WRONG), {k: said(v) for k, v in RIGHT.items()}
        score = []
        for i in range(0, len(clips), 16):
            part = [resample_poly(c[2], 160, 147).astype(np.float32) for c in clips[i:i + 16]]
            a = unit(model.get_audio_features(**proc(audio=part, sampling_rate=48000, return_tensors="pt")))
            for v, c in zip(a, clips[i:i + 16]):
                w = wrong @ v
                score.append((float(np.max(right[c[1]] @ v)), float(np.max(w)), WRONG[int(np.argmax(w))]))
    return score


def pick():
    import soundfile as sf
    from make_audio import encode
    path = os.path.join(WORK, "picks.json")
    own = json.load(open(path)) if os.path.exists(path) else {}
    clips, lines, listen = [], [], []
    for f in sorted(glob.glob(os.path.join(WORK, "raw", "*", "*.wav"))):
        name = os.path.basename(os.path.dirname(f))
        kind = name.split("_")[0]
        if kind not in LENGTH:
            continue
        x, sr = sf.read(f, always_2d=True)
        x = x.mean(axis=1)
        if sr != 44100 or np.max(np.abs(x)) < 1e-3:
            continue
        clips.append(("_".join(name.split("_")[:2]), kind, cut(x, sr, kind), int(os.path.splitext(os.path.basename(f))[0])))
    scores = clap(clips)
    groups = {}
    for (name, kind, x, seed), (right, wrong, what) in zip(clips, scores):
        hz, voiced = pitch(x, 44100)
        length = len(x) / 44100
        s = right - wrong
        lo, hi = LENGTH[kind]
        if length < lo * 1.1:
            s -= 0.3
        if kind in ("pain", "death"):
            a, b = PITCH[name[-1]]
            s += 0.15 * voiced - (0.25 if voiced < 0.25 else 0.0) - (0.0 if a <= hz <= b else 0.2)
            if kind == "death":
                s += 0.05 * min(length, 1.8)
        groups.setdefault(name, []).append((s, seed, x, "%-8s %d  %.2f s  %4.0f Hz  voiced %.2f  right %.2f  wrong %.2f (%s)"
                                            "  = %.2f" % (name, seed, length, hz, voiced, right, wrong, what, s)))
    for name, group in sorted(groups.items()):
        kind = name.split("_")[0]
        group.sort(key=lambda g: -g[0])
        if name in own:
            group = [g for s in own[name] for g in group if g[1] == s] + [g for g in group if g[1] not in own[name]]
        count = TAKES.get(kind, 1)
        for i, (_, seed, x, line) in enumerate(group):
            lines.append(("* " if i < count else "  ") + line)
            if i >= count:
                continue
            y = level(helmet(x, 44100) if kind in TAKES else x, 44100, kind)
            file = "cry_%s_%s_%d.ogg" % (name[-1], kind, i + 1) if kind in TAKES else "sfx_%s.ogg" % kind
            encode(y[:, None], 44100, os.path.join(OUT, file), 4)
            listen += [y, np.zeros(int(0.45 * 44100))]
        listen.append(np.zeros(int(0.8 * 44100)))
    open(os.path.join(WORK, "report.txt"), "w", encoding="utf-8").write("\n".join(lines) + "\n")
    sf.write(os.path.join(WORK, "listen.wav"), np.concatenate(listen), 44100)
    print("\n".join(x for x in lines if x.startswith("*")))


if __name__ == "__main__":
    {"tasks": tasks, "pick": pick}[sys.argv[1]]()
