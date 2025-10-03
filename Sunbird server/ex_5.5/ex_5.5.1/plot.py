import matplotlib.pyplot as plt

# Data for the second graph
metrics_2 = ['CPI (Cycles Per Instruction)', 'IPC (Instructions Per Cycle)']
values_2 = [0.40051, 2.49682]

# Create a bar chart
plt.figure(figsize=(8, 6))
bars_2 = plt.bar(metrics_2, values_2, color=['orange', 'purple'])

# Add title and labels
plt.title('AVX2 VPXOR Throughput Analysis (Second Run)')
plt.ylabel('Value')

# Add the values on top of the bars
for bar in bars_2:
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2.0, yval, f'{yval:.5f}', va='bottom', ha='center')

# Save the plot
plt.savefig('avx2_throughput_analysis_2.png')

print("Plot saved as avx2_throughput_analysis_2.png")