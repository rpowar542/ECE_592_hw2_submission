import matplotlib.pyplot as plt
import numpy as np

# --- Data from Your Benchmarks ---

servers = ['Artemisia Server', 'Sunbird Server']
penalties = [16, 15] # Estimated Branch Misprediction Penalty in cycles

# --- Plotting the Results ---

plt.style.use('seaborn-v0_8-whitegrid')
fig, ax = plt.subplots(figsize=(8, 6))

# Create the bar chart
bars = ax.bar(servers, penalties, color=['#FF5733', '#337BFF'])

# --- Formatting the Plot ---

# Add the value label on top of each bar for clarity
ax.bar_label(bars, fmt='%d stages', fontsize=12, fontweight='bold')

ax.set_title('Comparison of Estimated Pipeline Depth', fontsize=16, fontweight='bold')
ax.set_ylabel('Branch Misprediction Penalty (Cycles)', fontsize=12)
ax.set_ylim(0, max(penalties) * 1.2) # Set y-axis limit to give some space

# Save the plot to a high-resolution file
output_filename = 'pipeline_depth_comparison.png'
plt.savefig(output_filename, dpi=300)

print(f"Plot successfully saved to '{output_filename}'")