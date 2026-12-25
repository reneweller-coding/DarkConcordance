r"""The voices of the human enemies in a fight: what they shout (seeing the hero, attacking, going round the side, waiting
for the others, taking cover, a blast, a comrade down, wounded, answering each other ...) in German and English, and their
cries of pain and of dying. Who they are and what they say: tools/calls.json.

    design   every voice once per language, shouting (Qwen3-TTS VoiceDesign) -> tools/calls/<voice>_<lang>.flac (kept),
             and the cries' candidates -> work/calls/cry/<voice>_<pain|death>/<n>.wav
    speak    every line cloned from its voice, some takes of each -> work/calls/<lang>/<voice>_<line>.<take>.wav
    judge    what a listener hears in every take: Whisper writes down the words, CED (AudioSet's 527 kinds of sound)
             says whether it is a shout or a scream, or a baby, a siren, a sheep -> work/calls/scores.json
    pick     the best takes, as from inside a helmet, all equally loud ->
             assets/voice/<lang>/calls/<voice>_<line>.ogg, assets/sound/cry_<voice>_<pain|death>_<n>.ogg,
             work/calls/report.txt and work/calls/listen_<lang>.wav, listen_cries.wav

    set PYTHONNOUSERSITE=1
    python G:\Tools\Games\gpu_card.py run --label "calls" --below-normal -- \
        G:\Tools\VoiceLab\env-qwen\python.exe tools\make_calls.py design speak judge
    G:\Tools\VoiceLab\env-qwen\python.exe tools\make_calls.py pick          (no graphics card)

Everything there already is kept, so a run can be stopped and started again. Nothing is downloaded. work/calls/no.json
lists takes that a listener struck out: ["a_pain/07", "de/a_spot.1.0", ...].
"""
import argparse
import collections
import difflib
import glob
import json
import os
import re
import sys
import time

os.environ.setdefault("HF_HUB_OFFLINE", "1")

import numpy as np
import soundfile as sf

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from make_cries import cut, helmet, level, pitch  # noqa: E402  (the cries' own cutting and levelling)

MODELS = r"G:\Tools\VoiceLab\models"
WORK = os.path.join(ROOT, "work", "calls")
REFS = os.path.join(ROOT, "tools", "calls")
LANGS = {"de": "German", "en": "English"}
BATCH = 24
REF_TAKES = 10                             # tries at a voice, the best kept
LINE_TAKES = 1                             # takes of each line at first; a bad one gets more
CRY_TAKES = {"pain": 8, "death": 7}        # tries at each wording of a cry
KEEP = {"pain": 6, "death": 4}             # cries of each voice in the game
CALL_LOUD = -15.0                          # the loudest 300 ms of a call, K-weighted (dB); a cry of pain is the same

REF_TEXT = {"de": "Achtung! Da vorne! Alle in Deckung! Los, los, bewegt euch! Nicht stehen bleiben! Hierher!",
            "en": "Look out! Up ahead! Everybody into cover! Go, go, keep moving! Don't stop now! Over here!"}
SHOUT = " Shouting at the top of their lungs across a loud battlefield, urgent, strained, breathless, real and unpolished."
# What a cry is asked for as: its wording and how it is meant.
CRIES = {"pain": [("Aargh!", "is hit by a bullet and cries out in sudden sharp pain, one short raw yell through clenched teeth"),
                  ("Ungh!", "takes a hard blow in the ribs, one short winded grunt of pain, no words"),
                  ("Ah! Hngh...", "is burnt on the arm, gasps and groans in pain, no words"),
                  ("Uagh!", "is struck down, a short hoarse cry of pain, no words")],
         "death": [("Aaaaaargh!", "is mortally wounded and screams in agony, one long raw scream, no words"),
                   ("Aaah! Hnnngh...", "is dying, a hoarse cry that breaks off into a last groan, no words"),
                   ("Uuuuuh...", "collapses, a last long groan as the breath leaves the body, no words")]}
# AudioSet's kinds that a cry may be, and those that make it ridiculous.
GOOD = {"Screaming": 1.0, "Yell": 1.0, "Shout": 0.9, "Groan": 1.0, "Grunt": 1.0, "Bellow": 0.7, "Gasp": 0.7, "Wail": 0.5,
        "Battle cry": 0.8, "Male speech": 0.3, "Female speech": 0.3, "Speech": 0.2, "Roar": 0.3, "Whimper": 0.3,
        "Crying": 0.3, "Pant": 0.4}
BAD = {"Baby cry": 2.0, "Siren": 2.0, "Theremin": 2.0, "Police car (siren)": 2.0, "Whoop": 1.2, "Laughter": 1.6,
       "Giggle": 1.6, "Snicker": 1.6, "Belly laugh": 1.6, "Chuckle": 1.6, "Baby laughter": 2.0, "Singing": 1.6,
       "Yodeling": 2.0, "Chant": 1.2, "Child singing": 2.0, "Child speech": 1.5, "Children shouting": 1.5, "Animal": 1.2,
       "Domestic animals": 1.2, "Dog": 1.4, "Cat": 1.4, "Meow": 1.6, "Livestock": 1.4, "Cattle": 1.6, "Moo": 2.0,
       "Goat": 2.0, "Sheep": 2.0, "Bleat": 2.0, "Pig": 1.6, "Oink": 1.6, "Horse": 1.4, "Fowl": 1.4, "Bird": 1.4,
       "Crow": 1.6, "Caw": 1.6, "Owl": 1.6, "Howl": 1.0, "Fart": 2.0, "Burping": 2.0, "Hiccup": 1.6, "Sneeze": 1.6,
       "Cough": 0.8, "Snoring": 1.4, "Chainsaw": 1.6, "Music": 1.0, "Whistle": 1.2, "Whistling": 1.2, "Sound effect": 0.4,
       "Echo": 0.3, "Vehicle": 0.8, "Engine": 0.8, "Humming": 1.2, "Yawn": 1.4, "Sigh": 0.2}


def spec():
    return json.load(open(os.path.join(ROOT, "tools", "calls.json"), encoding="utf-8"))


def ref_text(d, lang):
    """What a voice is made known by: shouted orders, or its own quiet words ("ref")."""
    return d["ref"][list(LANGS).index(lang)] if "ref" in d else REF_TEXT[lang]


def foes():
    """The kinds of human enemies: name -> (their voices, what they speak through, their pitch)."""
    rows = [l.split() for l in open(os.path.join(ROOT, "assets", "voice", "foes.txt"), encoding="utf-8")
            if l.strip() and not l.startswith("#")]
    return {r[0]: (r[1], r[2], float(r[3])) for r in rows}


def jobs(s):
    """Every line of every voice: (language, voice, file) -> text. A voice may belong to one people alone ("only"), and
    what one kind of enemy says is only spoken by the voices of that kind."""
    out, own, kinds = {}, {d["only"] for d in s["voices"].values() if "only" in d}, foes()
    for kind, lines in s["lines"].items():
        people = kind.split(".")[1] if "." in kind else ""
        for n, words in enumerate(lines, 1):
            for v, d in s["voices"].items():
                if d.get("only", "") != (people if people in own else "") or (people in kinds and v not in kinds[people][0]):
                    continue
                for lang, text in zip(LANGS, words):
                    out[(lang, v, "%s.%d" % (kind, n))] = text
    return out


def tts(name):
    import torch
    from qwen_tts import Qwen3TTSModel
    return Qwen3TTSModel.from_pretrained(os.path.join(MODELS, "Qwen3-TTS-12Hz-1.7B-" + name), device_map="cuda:0",
                                         dtype=torch.bfloat16, attn_implementation="sdpa")


def let_go():
    import gc

    import torch
    gc.collect()
    torch.cuda.empty_cache()


def write(path, wav, sr):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    sf.write(path, wav, sr)


def design(s, only):
    """The voices and the cries' candidates."""
    todo = []
    for v, d in s["voices"].items():
        if only and v not in only:
            continue
        for lang in LANGS:
            if not os.path.exists(os.path.join(REFS, "%s_%s.flac" % (v, lang))):
                todo += [(os.path.join(WORK, "ref", "%s_%s.%d.wav" % (v, lang, k)), ref_text(d, lang),
                          d["who"] + d.get("manner", SHOUT), lang) for k in range(REF_TAKES)]
        for kind, ways in ({} if "only" in d else CRIES).items():
            for w, (text, how) in enumerate(ways):
                todo += [(os.path.join(WORK, "cry", "%s_%s" % (v, kind), "%d%02d.wav" % (w + 1, k)), text,
                          "%s %s %s. Real, raw and frightening, not acted, not comical." % (d["who"], d.get("they", "He"), how),
                          "en") for k in range(CRY_TAKES[kind])]
    todo = [t for t in todo if not os.path.exists(t[0])]
    print("design: %d takes" % len(todo), flush=True)
    if not todo:
        return
    model, t0 = tts("VoiceDesign"), time.time()
    todo.sort(key=lambda t: (len(t[1]), t[0]))
    for i in range(0, len(todo), BATCH):
        part = todo[i:i + BATCH]
        wavs, sr = model.generate_voice_design(text=[t[1] for t in part], instruct=[t[2] for t in part],
                                               language=[LANGS[t[3]] for t in part],
                                               max_new_tokens=int(12.5 * (max(len(t[1]) for t in part) / 9.0 + 3.0)))
        for t, w in zip(part, wavs):
            write(t[0], w, sr)
        print("  %d/%d  %.0f s" % (min(i + BATCH, len(todo)), len(todo), time.time() - t0), flush=True)
    del model
    let_go()


class Ear:
    """What a listener hears: the words (Whisper) and the kind of sound (CED)."""

    def __init__(self, words=True):
        import csv
        import tempfile

        import torch
        import transformers.utils as tu
        import transformers.utils.hub as hub
        real = hub.cached_file

        def cached(path_or_repo_id=None, filename=None, **k):   # the labels' table is not here, the names are in its config
            if filename != "class_labels_indices.csv":
                return real(path_or_repo_id=path_or_repo_id, filename=filename, **k)
            labels = json.load(open(real(path_or_repo_id="mispeech/ced-base", filename="config.json"), encoding="utf-8"))
            out = os.path.join(tempfile.gettempdir(), "ced_labels.csv")
            with open(out, "w", newline="") as f:
                csv.writer(f).writerows([["index", "mid", "display_name"]]
                                        + [[i, "x", n] for i, n in labels["id2label"].items()])
            return out
        hub.cached_file = tu.cached_file = cached
        from transformers import (AutoFeatureExtractor, AutoModelForAudioClassification, WhisperForConditionalGeneration,
                                  WhisperProcessor)
        self.torch, self.dev = torch, "cuda:0" if torch.cuda.is_available() else "cpu"
        self.fe = AutoFeatureExtractor.from_pretrained("mispeech/ced-base", trust_remote_code=True)
        self.ced = AutoModelForAudioClassification.from_pretrained("mispeech/ced-base", trust_remote_code=True)
        self.ced = self.ced.eval().to(self.dev)
        # (From the file itself: some names stand there twice, and the library drops those kinds.)
        table = json.load(open(real(path_or_repo_id="mispeech/ced-base", filename="config.json"), encoding="utf-8"))
        self.names = {int(k): v for k, v in table["id2label"].items()}
        if words:
            w = "openai/whisper-large-v3-turbo"
            self.proc = WhisperProcessor.from_pretrained(w)
            self.asr = WhisperForConditionalGeneration.from_pretrained(w, dtype=torch.float16).eval().to(self.dev)

    @staticmethod
    def at16(x, sr):
        from math import gcd

        from scipy.signal import resample_poly
        g = gcd(16000, int(sr))
        return resample_poly(x, 16000 // g, int(sr) // g).astype(np.float32)

    def kinds(self, x, sr):
        """{kind of sound: how sure}, the surest dozen."""
        y = self.at16(x, sr)
        y = np.concatenate([y, np.zeros(max(0, 16000 - len(y)), np.float32)])
        with self.torch.inference_mode():
            q = {k: v.to(self.dev) for k, v in self.fe(y, sampling_rate=16000, return_tensors="pt").items()}
            p = self.ced(**q).logits[0].float().cpu()
        top = p.topk(12)
        return {self.names[int(i)]: round(float(v), 3) for v, i in zip(top.values, top.indices)}

    def to(self, dev):
        """Off the card while somebody speaks (both together fill it, and it crawls), and back."""
        self.dev = dev if self.torch.cuda.is_available() else "cpu"
        self.ced.to(self.dev)
        self.asr.to(self.dev)
        let_go()

    def heard(self, clips, lang):
        """The words of some clips [(samples, rate)]."""
        with self.torch.inference_mode():
            q = self.proc([self.at16(x, sr) for x, sr in clips], sampling_rate=16000, return_tensors="pt")
            ids = self.asr.generate(q.input_features.to(self.dev, self.torch.float16), language=lang, task="transcribe",
                                    max_new_tokens=60)
        return [t.strip() for t in self.proc.batch_decode(ids, skip_special_tokens=True)]


def plain(text):
    return re.sub(r"[^a-z0-9äöüß ]", "", text.lower().replace("-", " ")).strip()


NUMBERS = {"1": "eins one", "2": "zwei two", "3": "drei three", "4": "vier four", "5": "fünf five", "6": "sechs six",
           "7": "sieben seven", "8": "acht eight", "9": "neun nine", "10": "zehn ten", "20": "zwanzig twenty"}


def said(text, heard):
    """How much of the text was heard (1: all of it and nothing else)."""
    want = plain(text)
    words = [next((n for n in NUMBERS.get(w, "").split() if n in want), w) for w in plain(heard).split()]
    return difflib.SequenceMatcher(None, want, " ".join(words)).ratio()


def right_manner(k, d):
    """Shouted as it should be; a quiet voice ("manner"): not shouted."""
    return 1.0 - loud_kind(k) if "manner" in d else loud_kind(k)


def loud_kind(k):
    """How much a call sounds shouted rather than read out."""
    return min(1.0, k.get("Shout", 0) + k.get("Yell", 0) + 0.8 * k.get("Screaming", 0) + 0.8 * k.get("Bellow", 0)
               + 0.8 * k.get("Battle cry", 0))


def worth(k):
    """What a cry is worth by its kinds of sound."""
    return min(1.0, sum(GOOD.get(n, 0) * p for n, p in k.items())) - sum(BAD.get(n, 0) * p for n, p in k.items())


def scores():
    path = os.path.join(WORK, "scores.json")
    return json.load(open(path, encoding="utf-8")) if os.path.exists(path) else {}


def keep_scores(s):
    json.dump(s, open(os.path.join(WORK, "scores.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=0)


def judge_lines(ear, files, texts, lang, done):
    """Files of one language: what is heard in them and how loud it is said."""
    files = [f for f in files if f not in done]
    for i in range(0, len(files), 32):
        part = [sf.read(os.path.join(WORK, f)) for f in files[i:i + 32]]
        for f, (x, sr), h in zip(files[i:i + 32], part, ear.heard(part, lang)):
            hz, voiced = pitch(x, sr)
            done[f] = {"heard": h, "said": round(said(texts[f], h), 3), "kinds": ear.kinds(x, sr), "hz": round(hz),
                       "seconds": round(len(x) / sr, 2)}


def take_worth(r, text, d, lang):
    """How good a take of a call is: the right words, shouted, neither rushed nor dragged out, in the voice's own range."""
    rate = len(text) / max(0.2, r["seconds"])
    lo, hi = d["shout"]
    return (2.0 * r["said"] + 0.8 * right_manner(r["kinds"], d) - (0.6 if rate < 5 else 0.0) - (0.4 if rate > 28 else 0.0)
            - (0.0 if lo <= r["hz"] <= hi else 0.5) - 1.5 * sum(r["kinds"].get(b, 0) for b in ("Singing", "Music", "Laughter",
                                                                                         "Child speech", "Baby cry")))


def choose_refs(s, ear, done):
    """The voice that shouts best, out of its tries."""
    os.makedirs(REFS, exist_ok=True)
    for v, d in s["voices"].items():
        for lang in LANGS:
            out = os.path.join(REFS, "%s_%s.flac" % (v, lang))
            files = ["ref/" + os.path.basename(f) for f in glob.glob(os.path.join(WORK, "ref", "%s_%s.*.wav" % (v, lang)))]
            if os.path.exists(out) or not files:
                continue
            judge_lines(ear, files, {f: ref_text(d, lang) for f in files}, lang, done)
            rank = sorted(files, key=lambda f: -take_worth(done[f], ref_text(d, lang), d, lang))
            r = done[rank[0]]
            print("voice %s %s: said %.2f shouted %.2f %d Hz %.1f s (%s)" % (
                v, lang, r["said"], loud_kind(r["kinds"]), r["hz"], r["seconds"],
                " ".join("%.2f" % loud_kind(done[f]["kinds"]) for f in rank)), flush=True)
            x, sr = sf.read(os.path.join(WORK, rank[0]))
            sf.write(out, x, sr)
            open(out[:-5] + ".txt", "w", encoding="utf-8").write(ref_text(d, lang) + "\n")


def clone(todo, t0):
    """Speaks (language, voice, text, file) from the voices' own recordings."""
    model = tts("Base")
    groups = collections.defaultdict(list)
    for lang, v, text, file in todo:
        groups[(lang, v)].append((text, file))
    n = 0
    for (lang, v), lines in sorted(groups.items()):
        ref = os.path.join(REFS, "%s_%s.flac" % (v, lang))
        prompt = model.create_voice_clone_prompt(ref_audio=ref, ref_text=open(ref[:-5] + ".txt", encoding="utf-8").read().strip())
        lines.sort(key=lambda l: len(l[0]))
        for i in range(0, len(lines), BATCH):
            part = lines[i:i + BATCH]
            wavs, sr = model.generate_voice_clone(text=[t for t, _ in part], language=[LANGS[lang]] * len(part),
                                                  voice_clone_prompt=prompt * len(part),
                                                  max_new_tokens=int(12.5 * (max(len(t) for t, _ in part) / 9.0 + 2.5)))
            for (_, file), w in zip(part, wavs):
                write(os.path.join(WORK, file), w, sr)
            n += len(part)
        print("  %d/%d  %s %s  %.0f s" % (n, len(todo), v, lang, time.time() - t0), flush=True)
        let_go()
    del model
    let_go()


def takes(lang, v, line):
    return sorted(os.path.relpath(f, WORK).replace("\\", "/")
                  for f in glob.glob(os.path.join(WORK, lang, "%s_%s.[0-9].wav" % (v, line))))


def fine(r, text):
    """A take that needs no other: the right words at a speaking pace, and nothing sung, laughed or childish in it. (How much
    it sounds shouted only ranks the takes: that is the voice's own doing, more takes of a line do not change it.)"""
    odd = sum(r["kinds"].get(b, 0) for b in ("Singing", "Music", "Laughter", "Baby cry"))
    return r["said"] >= 0.9 and 4 <= len(text) / max(0.2, r["seconds"]) <= 30 and odd < 0.25


def speak(s, only):
    """Every line, and again the ones no take of which is right."""
    done, t0, all_ = scores(), time.time(), jobs(s)
    ear = Ear()
    choose_refs(s, ear, done)
    for lang in LANGS:   # takes of an earlier run that was stopped
        mine = {f: text for (l, v, line), text in all_.items() if l == lang and (not only or v in only)
                for f in takes(l, v, line)}
        judge_lines(ear, list(mine), mine, lang, done)
    keep_scores(done)
    for again in range(3):
        todo = []
        for (lang, v, line), text in all_.items():
            if only and v not in only:
                continue
            have = takes(lang, v, line)
            good = any(f in done and fine(done[f], text) for f in have)
            want = LINE_TAKES if not again else 0 if good else len(have) + 2
            todo += [(lang, v, text, "%s/%s_%s.%d.wav" % (lang, v, line, k)) for k in range(len(have), min(want, 10))]
        print("speak, round %d: %d takes" % (again + 1, len(todo)), flush=True)
        if not todo:
            continue
        ear.to("cpu")
        clone(todo, t0)
        ear.to("cuda:0")
        for lang in LANGS:
            mine = {file: text for l, _, text, file in todo if l == lang}
            judge_lines(ear, list(mine), mine, lang, done)
        keep_scores(done)
    print("spoken and heard after %.0f s" % (time.time() - t0), flush=True)


def judge(s, only):
    """The cries: cut to their event, then heard."""
    done, ear = scores(), Ear(words=False)
    files = ["cry/%s/%s" % (os.path.basename(os.path.dirname(f)), os.path.basename(f))
             for f in sorted(glob.glob(os.path.join(WORK, "cry", "*", "*.wav")))]
    for f in files:
        if f in done:
            continue
        x, sr = sf.read(os.path.join(WORK, f))
        if np.max(np.abs(x)) < 1e-3:
            continue
        y = cut(x, sr, f.split("/")[1].split("_")[1])
        hz, voiced = pitch(y, sr)
        done[f] = {"kinds": ear.kinds(helmet(y, sr), sr), "hz": round(hz), "voiced": round(voiced, 2),
                   "seconds": round(len(y) / sr, 2)}
    keep_scores(done)
    print("%d cries heard" % len(files), flush=True)


def pick(s, only):
    from make_audio import encode
    done, report, listen = scores(), [], collections.defaultdict(list)
    path = os.path.join(WORK, "no.json")
    no = set(json.load(open(path, encoding="utf-8"))) if os.path.exists(path) else set()
    gap = lambda sr, t: np.zeros(int(t * sr))   # noqa: E731
    for (lang, v, line), text in jobs(s).items():
        if only and v not in only:
            continue
        have = [f for f in takes(lang, v, line) if f in done and f[:-4] not in no]
        out = os.path.join(ROOT, "assets", "voice", lang, "calls", "%s_%s.ogg" % (v, line))
        if not have:
            continue
        have.sort(key=lambda f: -take_worth(done[f], text, s["voices"][v], lang))
        r = done[have[0]]
        ok = r["said"] >= 0.8
        report.append("%s %-30s said %.2f shouted %.2f %4d Hz %.1f s  %s | %s" % (
            "*" if ok else "-", have[0], r["said"], loud_kind(r["kinds"]), r["hz"], r["seconds"], text, r["heard"]))
        if not ok:   # nobody understands it: this voice does without the line
            if os.path.exists(out):
                os.remove(out)
            continue
        x, sr = sf.read(os.path.join(WORK, have[0]))
        x = trim(x, sr)
        y = level(radio(x, sr) if line.startswith("reply") else helmet(x, sr), sr, "pain")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        encode(y[:, None], sr, out, 3)
        listen["listen_" + lang] += [y, gap(sr, 0.35)]
    for v, d in s["voices"].items():
        if only and v not in only:
            continue
        for kind, count in ({} if "only" in d else KEEP).items():
            rank = []
            for f in [f for f in done if f.startswith("cry/%s_%s/" % (v, kind)) and f[4:-4] not in no]:
                r = done[f]
                lo, hi = d["cry"]
                w = worth(r["kinds"]) - (0.0 if lo <= r["hz"] <= hi or r["voiced"] < 0.3 else 0.5)
                w -= 0.5 if r["seconds"] < (0.15 if kind == "pain" else 0.45) else 0.0
                rank.append((w, f))
            rank.sort(reverse=True)
            chosen, ways = [], collections.Counter()   # not all of one wording
            for w, f in rank:
                way = os.path.basename(f)[0]
                if len(chosen) < count and ways[way] < (count + 1) // 2 and (w >= 0.15 or len(chosen) < 2):   # rather fewer
                    chosen.append(f)
                    ways[way] += 1
            for old in glob.glob(os.path.join(ROOT, "assets", "sound", "cry_%s_%s_*.ogg" % (v, kind))):
                os.remove(old)
            for w, f in rank:
                r = done[f]
                report.append("%s %-22s %.2f  %4d Hz %.2f s  %s" % (
                    "*" if f in chosen else " ", f, w, r["hz"], r["seconds"],
                    "  ".join("%s %.2f" % kv for kv in list(r["kinds"].items())[:5])))
            for n, f in enumerate(chosen, 1):
                x, sr = sf.read(os.path.join(WORK, f))
                y = level(helmet(cut(x, sr, kind), sr), sr, kind)
                encode(y[:, None], sr, os.path.join(ROOT, "assets", "sound", "cry_%s_%s_%d.ogg" % (v, kind, n)), 4)
                listen["listen_cries"] += [y, gap(sr, 0.45)]
        listen["listen_cries"].append(gap(24000, 0.8))
    open(os.path.join(WORK, "report.txt"), "w", encoding="utf-8").write("\n".join(report) + "\n")
    for name, parts in listen.items():
        sf.write(os.path.join(WORK, name + ".wav"), np.concatenate(parts), 24000)
    bad = [l for l in report if l.startswith("-")]
    print("%d lines, %d of them left out" % (len([l for l in report if "said" in l]), len(bad)))
    print("\n".join(bad))


def trim(x, sr):
    from make_voices import trim as t
    return t(x, sr)


def radio(x, sr):
    """An answer over the squad's radio: a click, the voice in a narrow band, a click."""
    from make_voices import radio as r
    rng = np.random.default_rng(len(x))
    n = int(0.03 * sr)
    click = rng.normal(0.0, 1.0, n) * np.exp(-np.arange(n) / (0.007 * sr)) * 0.25
    y = r(x, sr)
    return np.r_[click, np.zeros(int(0.03 * sr)), y / (np.max(np.abs(y)) + 1e-9), np.zeros(int(0.02 * sr)), click * 0.8]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("steps", nargs="+", choices=["design", "speak", "judge", "pick"])
    ap.add_argument("--voices", nargs="*", default=[])
    a = ap.parse_args()
    if os.name == "nt":
        import ctypes
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x00004000)
    import torch
    torch.set_num_threads(3)
    os.makedirs(WORK, exist_ok=True)
    for step in a.steps:
        {"design": design, "speak": speak, "judge": judge, "pick": pick}[step](spec(), a.voices)


if __name__ == "__main__":
    main()
