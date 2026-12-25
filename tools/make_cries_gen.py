r"""Paints the candidates of tools/make_cries.py with Stable Audio Open 1.0 (already in the local Hugging Face cache;
nothing is downloaded), several at once. Runs in the AudioGenerator venv, below normal priority; existing candidates
are skipped, so a run can be stopped and started again.

    python G:\Tools\Games\gpu_card.py run --label "cries" --below-normal -- \
        G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools\make_cries_gen.py work\cries\tasks.json
"""
import json
import os
import sys
import time

os.environ.setdefault("HF_HUB_OFFLINE", "1")

import soundfile as sf  # noqa: E402
import torch  # noqa: E402
from diffusers import StableAudioPipeline  # noqa: E402
from diffusers.schedulers import scheduling_cosine_dpmsolver_multistep  # noqa: E402

BATCH = 5
STEPS = 70


class PlainNoise:
    """The scheduler's noise, drawn step by step. Its own comes out of a Brownian tree on the processor: the same normal
    numbers for steps that follow one another, but 24 of a batch's 30 seconds, the card idle meanwhile."""

    def __init__(self, x, sigma_min=None, sigma_max=None, seed=None, transform=None):
        seeds = seed if isinstance(seed, (list, tuple)) else [seed] * len(x)
        self.like = x
        self.by = [torch.Generator(x.device).manual_seed((int(s) ^ 0x5EED) & 0x7FFFFFFF) for s in seeds]

    def __call__(self, sigma, sigma_next):
        x = self.like
        return torch.stack([torch.randn(x.shape[1:], generator=g, device=x.device, dtype=x.dtype) for g in self.by])


scheduling_cosine_dpmsolver_multistep.BrownianTreeNoiseSampler = PlainNoise


def main():
    if os.name == "nt":
        import ctypes
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x00004000)
    todo = []
    for t in json.load(open(sys.argv[1], encoding="utf-8")):
        os.makedirs(t["out"], exist_ok=True)
        left = [s for s in t["seeds"] if not os.path.exists(os.path.join(t["out"], "%05d.wav" % s))]
        todo += [(t, left[i:i + BATCH]) for i in range(0, len(left), BATCH)]
    count = sum(len(s) for _, s in todo)
    print("%d candidates" % count, flush=True)
    if not todo:
        return
    t0 = time.time()
    pipe = StableAudioPipeline.from_pretrained("stabilityai/stable-audio-open-1.0", torch_dtype=torch.float16)
    pipe = pipe.to("cuda")
    pipe.set_progress_bar_config(disable=True)
    done = 0
    for t, seeds in todo:
        with torch.inference_mode():
            audio = pipe(t["prompt"], negative_prompt=t["negative"], num_inference_steps=STEPS,
                         audio_end_in_s=float(t["seconds"]), num_waveforms_per_prompt=len(seeds),
                         generator=[torch.Generator("cuda").manual_seed(s) for s in seeds], output_type="latent").audios
            # Only the beginning is wanted: all 47 s of five takes fill 30 GB, and then every batch takes minutes.
            step, rate = pipe.vae.hop_length, pipe.vae.sampling_rate
            audio = pipe.vae.decode(audio[:, :, :int(t["seconds"] * rate / step) + 12]).sample
            audio = audio[:, :, :int(t["seconds"] * rate)]
        for s, a in zip(seeds, audio):
            sf.write(os.path.join(t["out"], "%05d.wav" % s), a.float().cpu().numpy().T, pipe.vae.sampling_rate)
        del audio
        torch.cuda.empty_cache()
        done += len(seeds)
        print("%d/%d  %.0f s" % (done, count, time.time() - t0), flush=True)


if __name__ == "__main__":
    main()
