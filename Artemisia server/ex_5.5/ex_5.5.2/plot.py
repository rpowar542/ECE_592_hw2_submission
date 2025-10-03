import matplotlib.pyplot as plt
import numpy as np

# Data for the latency graph
latency_metrics = ['Total Cycles (w/ ops)', 'Loop Overhead Cycles', 'Net Cycles (for ops)']
latency_values = [431790518, 53965492, 377825026]
latency_per_op = 1.25942

# Create a figure with two subplots
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8), gridspec_kw={'height_ratios': [3, 1]})

# First subplot for cycle counts
bars1 = ax1.bar(latency_metrics, latency_values, color=['red', 'yellow', 'green'])
ax1.set_title('AVX2 VPXOR Latency Analysis - Cycle Counts')
ax1.set_ylabel('Cycles')

# Add values on top of the bars for the first subplot
for bar in bars1:
    yval = bar.get_height()
    ax1.text(bar.get_x() + bar.get_width()/2.0, yval, f'{int(yval)}', va='bottom', ha='center')

# Second subplot for Latency (Cycles/Op)
bars2 = ax2.bar(['Latency (Cycles/Op)'], [latency_per_op], color='cyan')
ax2.set_title('Latency per Operation')
ax2.set_ylabel('Cycles/Operation')

# Add value on top of the bar for the second subplot
for bar in bars2:
    yval = bar.get_height()
    ax2.text(bar.get_x() + bar.get_width()/2.0, yval, f'{yval:.5f}', va='bottom', ha='center')

plt.tight_layout()
plt.savefig('avx2_latency_analysis.png')

print("Plot saved as avx2_latency_analysis.png")