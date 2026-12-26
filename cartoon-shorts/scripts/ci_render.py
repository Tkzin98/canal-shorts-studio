#!/usr/bin/env python3
"""Parallel GitHub Actions rendering helper for cartoon-shorts.
Splits any film into exact 30fps frame-aligned chunks so up to 20 GitHub runners
render Full HD (1080x1920) simultaneously in ~3-5 minutes total.
"""
import argparse, json, math, os, shutil, subprocess, sys
from pathlib import Path

SKILL = Path(__file__).resolve().parent.parent
ENGINE = SKILL / "engine"
FPS = 30

# Reuse build logic from short.py
sys.path.insert(0, str(Path(__file__).resolve().parent))
import short as cs


def cmd_plan(a):
    s = cs.Scene(a.scene)
    shots = s.shots()
    total = max((q[2] for q in shots), default=0.0)
    total_frames = max(1, int(round(total * FPS)))
    chunk_frames = max(15, int(round(a.chunk_seconds * FPS)))
    # Cap at max_chunks (default 20 parallel runners) by growing chunk_frames if needed
    if math.ceil(total_frames / chunk_frames) > a.max_chunks:
        chunk_frames = math.ceil(total_frames / a.max_chunks)

    chunks = []
    idx = 0
    f0 = 0
    while f0 < total_frames:
        f1 = min(total_frames, f0 + chunk_frames)
        chunks.append({
            "idx": f"{idx:03d}",
            "from": f"{f0 / FPS:.6f}",
            "to": f"{f1 / FPS:.6f}",
            "frames": f1 - f0,
        })
        idx += 1
        f0 = f1

    out_dir = Path(a.out_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    bin_dst = out_dir / "scene_bin"
    shutil.copy2(s.binary, bin_dst)
    os.chmod(bin_dst, 0o755)

    meta = {
        "scene": s.name,
        "stem": s.stem,
        "total_seconds": round(total, 3),
        "total_frames": total_frames,
        "chunks": chunks,
    }
    (out_dir / "plan.json").write_text(json.dumps(meta, indent=2), encoding="utf-8")
    print(json.dumps(meta))


def cmd_chunk(a):
    env = dict(os.environ, RK_ROOT=str(ENGINE))
    out = Path(a.out).resolve()
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [
        str(Path(a.binary).resolve()),
        "video",
        a.scene_name,
        str(out),
        "--from", str(a.start),
        "--to", str(a.end),
        "--fps", str(FPS),
        "--crf", str(a.crf),
    ]
    if a.half:
        cmd.append("--half")
    r = subprocess.run(cmd, cwd=ENGINE, env=env)
    sys.exit(r.returncode)


def cmd_join(a):
    chunks_dir = Path(a.chunks_dir).resolve()
    files = sorted(chunks_dir.rglob("chunk_*.mp4"))
    if not files:
        sys.exit(f"No chunk_*.mp4 files found under {chunks_dir}")
    out = Path(a.out).resolve()
    out.parent.mkdir(parents=True, exist_ok=True)
    list_file = out.parent / "concat_list.txt"
    list_file.write_text("\n".join(f"file '{f.as_posix()}'" for f in files) + "\n", encoding="utf-8")

    joined = out if not a.voice else out.with_name(out.stem + "_silent.mp4")
    subprocess.run([
        "ffmpeg", "-v", "error", "-y",
        "-f", "concat", "-safe", "0", "-i", str(list_file),
        "-c", "copy", "-movflags", "+faststart", str(joined)
    ], check=True)

    if a.voice:
        voice = Path(a.voice).resolve()
        if not voice.exists():
            sys.exit(f"Voice file not found: {voice}")
        dur = cs.duration(joined)
        subprocess.run([
            "ffmpeg", "-v", "error", "-y",
            "-i", str(joined), "-i", str(voice),
            "-map", "0:v", "-map", "1:a:0",
            "-c:v", "copy", "-c:a", "aac", "-b:a", "192k",
            "-af", "apad", "-t", f"{dur:.4f}",
            "-movflags", "+faststart", str(out)
        ], check=True)
        joined.unlink(missing_ok=True)

    list_file.unlink(missing_ok=True)
    print(f"Joined {len(files)} chunks -> {out} ({cs.duration(out):.2f} s, {out.stat().st_size / 1e6:.2f} MB)")


def main():
    p = argparse.ArgumentParser(description="Parallel CI renderer for cartoon-shorts")
    sub = p.add_subparsers(dest="cmd", required=True)

    q = sub.add_parser("plan")
    q.add_argument("scene")
    q.add_argument("--out-dir", default="ci_dist")
    q.add_argument("--chunk-seconds", type=float, default=1.5)
    q.add_argument("--max-chunks", type=int, default=20)
    q.set_defaults(fn=cmd_plan)

    q = sub.add_parser("chunk")
    q.add_argument("binary")
    q.add_argument("scene_name")
    q.add_argument("--from", dest="start", required=True)
    q.add_argument("--to", dest="end", required=True)
    q.add_argument("--out", required=True)
    q.add_argument("--half", action="store_true")
    q.add_argument("--crf", default="14")
    q.set_defaults(fn=cmd_chunk)

    q = sub.add_parser("join")
    q.add_argument("chunks_dir")
    q.add_argument("out")
    q.add_argument("--voice", default="")
    q.set_defaults(fn=cmd_join)

    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
