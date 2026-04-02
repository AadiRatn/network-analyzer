#Python graphs

import pandas as pd
import matplotlib.pyplot as plt
import os

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
csv_path = os.path.join(BASE_DIR, "packet_log.csv")

df = pd.read_csv("packet_log.csv")

df['timestamp'] = df['timestamp'] - df['timestamp'].min()

throughput = df.groupby('timestamp')['packet_size'].sum()

plt.plot(throughput.index, throughput.values)
plt.xlabel("Time (s)")
plt.ylabel("Bytes per second")
plt.title("Network Throughput Over Time")
plt.grid(True)

output_path = os.path.join(BASE_DIR, "throughput.png")
plt.savefig(output_path)
print(f"[+] Plot saved to {output_path}")
