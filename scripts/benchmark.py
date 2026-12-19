"""Üç sunum ayarını dönüşümlü ölçer ve atış sonuçlarını karşılaştırır."""

import csv
import math
import os
from pathlib import Path
import statistics
import subprocess
import sys


def measure(root, name):
    env = os.environ.copy()
    env.pop("YORUNGE_BENCH_VSYNC", None)
    if name == "sdl-sync":
        env["YORUNGE_BENCH_VSYNC"] = "1"
    target = "bench_mathot" if name == "mathot" else "bench_sdl"
    result = subprocess.run([root / target], env=env, capture_output=True,
                            text=True, timeout=60)
    print(name, result.stderr.strip(), file=sys.stderr, flush=True)
    result.check_returncode()
    return list(csv.DictReader(result.stdout.splitlines()))


def compare(rows, reference):
    if len(rows) != 400:
        raise ValueError("Eksik ölçüm")
    for i, row in enumerate(rows):
        ref = reference[i]
        if (int(row["round"]), int(row["step"])) != (i // 100 + 1, i % 100):
            raise ValueError("Tur veya adım sırası değişti")
        for key in ("state", "count"):
            if row[key] != ref[key]:
                raise ValueError(f"{i}. satırda {key} farklı")
        if not math.isclose(float(row["x"]), float(ref["x"]),
                            rel_tol=0, abs_tol=1e-10):
            raise ValueError(f"{i}. satırda konum farklı")
        drawn = i % 100 == 0 or 10 <= i % 100 <= 67
        if any((int(row[k]) > 0) != drawn for k in ("update_ns", "present_ns")):
            raise ValueError(f"{i}. satırda beklenmeyen çizim veya süre")


def report(name, rows):
    active = [r for r in rows if int(r["update_ns"])]
    update = [int(r["update_ns"]) / 1e6 for r in active]
    present = [int(r["present_ns"]) / 1e6 for r in active]
    total = sorted(u + p for u, p in zip(update, present))
    print(name, len(active), len(rows) - len(active),
          f"{statistics.median(update):.3f}", f"{statistics.median(present):.3f}",
          f"{statistics.median(total):.3f}", f"{total[math.ceil(.95 * len(total)) - 1]:.3f}")


def main(root):
    names = ["sdl", "sdl-sync", "mathot"]
    data = {key: [] for key in names}
    reference = None
    for turn in range(len(names)):
        for name in names[turn:] + names[:turn]:
            rows = measure(root, name)
            if reference is None:
                reference = rows
            compare(rows, reference)
            data[name].extend(rows)
            with (root / f"{name}-{turn}.csv").open("w", newline="") as out:
                writer = csv.DictWriter(out, fieldnames=rows[0])
                writer.writeheader()
                writer.writerows(rows)
    print("yol çizilen bekleyen hazırlık_p50 sunum_p50 toplam_p50 toplam_p95 (ms)")
    for name in names:
        report(name, data[name])


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve())
