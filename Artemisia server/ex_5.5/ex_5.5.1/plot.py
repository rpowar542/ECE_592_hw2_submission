import matplotlib.pyplot as plt

# Data
metrics = ['CPI (Cycles Per Instruction)', 'IPC (Instructions Per Cycle)']
values = [0.559819, 1.78629]

# Create a bar chart
plt.figure(figsize=(8, 6))
bars = plt.bar(metrics, values, color=['blue', 'green'])

# Add title and labels
plt.title('AVX2 VPXOR Throughput Analysis')
plt.ylabel('Value')

# Add the values on top of the bars
for bar in bars:
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2.0, yval, f'{yval:.6f}', va='bottom', ha='center')

# Save the plot
plt.savefig('avx2_throughput_analysis.png')

print("Plot saved as avx2_throughput_analysis.png")