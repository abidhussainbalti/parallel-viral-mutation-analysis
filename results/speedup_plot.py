import os
processes = [1, 2, 4, 8, 16]
times = [0.3738, 0.1862, 0.0947, 0.0515, 0.0620]
sequential_time = 0.9966
speedups = [sequential_time / t for t in times]
ideal = [float(p) for p in processes]
seq_datasets = [100, 1000, 5000, 10000]
seq_times = [0.0119, 0.1042, 0.4957, 0.9966]
par_times = [None, 0.0101, 0.0493, 0.0947]
output_dir = "../report/figures"
os.makedirs(output_dir, exist_ok=True)
try:
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))
    ax1.plot(processes, speedups, "bo-", linewidth=2, markersize=8, label="Actual speedup")
    ax1.plot(processes, ideal, "r--", linewidth=1.5, label="Ideal speedup")
    ax1.set_xlabel("Number of processes")
    ax1.set_ylabel("Speedup")
    ax1.set_title("Speedup vs Number of Processes")
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    ax1.set_xticks(processes)
    ax2.plot(seq_datasets, seq_times, "rs-", linewidth=2, markersize=8, label="Sequential")
    ax2.plot(seq_datasets[1:], par_times[1:], "bo-", linewidth=2, markersize=8, label="Parallel (4 processes)")
    ax2.set_xlabel("Number of sequences")
    ax2.set_ylabel("Time (seconds)")
    ax2.set_title("Execution Time vs Dataset Size")
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(output_dir + "/speedup_graphs.png", dpi=150, bbox_inches="tight")
    print("Graphs saved to report/figures/speedup_graphs.png")
except ImportError:
    print("matplotlib not available - printing text results")
    print("--- SPEEDUP TABLE (10,000 sequences) ---")
    print("Processes    Time(s)      Speedup      Ideal")
    print("-" * 48)
    for p, t, s, i in zip(processes, times, speedups, ideal):
        print(str(p).ljust(12) + str(round(t,4)).ljust(12) + str(round(s,2)).ljust(12) + str(i).ljust(12))
    print("--- SCALABILITY TABLE ---")
    print("Sequences    Sequential    Parallel(4p)  Speedup")
    print("-" * 50)
    for i in range(len(seq_datasets)):
        if par_times[i]:
            sp = round(seq_times[i] / par_times[i], 2)
            print(str(seq_datasets[i]).ljust(12) + str(seq_times[i]).ljust(14) + str(par_times[i]).ljust(14) + str(sp))
        else:
            print(str(seq_datasets[i]).ljust(12) + str(seq_times[i]).ljust(14) + "N/A".ljust(14) + "N/A")
