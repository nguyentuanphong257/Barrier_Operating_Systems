import csv
import glob
import os
import statistics
import sys
from collections import defaultdict

try:
    import matplotlib.pyplot as plt
except ImportError:
    print("Chua cai matplotlib. Cai bang lenh: pip install matplotlib")
    sys.exit(1)


def load_results(pattern):
    grouped = defaultdict(list)
    files = sorted(glob.glob(pattern))
    if not files:
        print(f"Khong tim thay file CSV nao khop mau: {pattern}")
        sys.exit(1)

    for path in files:
        with open(path, newline="", encoding="utf-8") as f:
            reader = csv.DictReader(f)
            for row in reader:
                key = (row["barrier_type"], int(row["thread_count"]))
                grouped[key].append({
                    "elapsed_sec": float(row["elapsed_sec"]),
                    "speedup": float(row["speedup"]) if row["speedup"] else 0.0,
                    "efficiency": float(row["efficiency"]) if row["efficiency"] else 0.0,
                })
    return grouped


def main():
    pattern = sys.argv[1] if len(sys.argv) > 1 else "results/gol_*.csv"
    grouped = load_results(pattern)

    barriers = sorted({b for b, _ in grouped.keys()})
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))

    for barrier in barriers:
        threads = sorted(n for b, n in grouped.keys() if b == barrier)
        mean_time = [statistics.mean(r["elapsed_sec"] for r in grouped[(barrier, n)]) for n in threads]
        mean_speedup = [statistics.mean(r["speedup"] for r in grouped[(barrier, n)]) for n in threads]
        mean_eff = [statistics.mean(r["efficiency"] for r in grouped[(barrier, n)]) for n in threads]

        axes[0].plot(threads, mean_time, marker="o", label=barrier)
        axes[1].plot(threads, mean_speedup, marker="o", label=barrier)
        axes[2].plot(threads, mean_eff, marker="o", label=barrier)

    axes[0].set_title("Execution Time (s)")
    axes[0].set_xlabel("Threads (N)")
    axes[0].set_ylabel("Seconds")
    axes[0].grid(True)
    axes[0].legend()

    axes[1].set_title("Speedup")
    axes[1].set_xlabel("Threads (N)")
    axes[1].set_ylabel("Speedup (x)")
    axes[1].grid(True)
    axes[1].legend()

    axes[2].set_title("Efficiency (%)")
    axes[2].set_xlabel("Threads (N)")
    axes[2].set_ylabel("Efficiency (%)")
    axes[2].grid(True)
    axes[2].legend()

    os.makedirs("results", exist_ok=True)
    out_img = "results/benchmark_plot.png"
    plt.tight_layout()
    plt.savefig(out_img, dpi=150)
    print(f"Da luu bieu do tai: {out_img}")


if __name__ == "__main__":
    main()