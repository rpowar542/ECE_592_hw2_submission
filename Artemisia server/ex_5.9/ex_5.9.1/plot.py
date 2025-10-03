import matplotlib.pyplot as plt
import numpy as np

# --- Data from Your Artemisia Benchmark ---

# The x-axis: Number of NOPs from 1 to 16
nops = np.arange(1, 17)

# The y-axis: Your measured time per NOP block
artemisia_data = [
    0.162, 0.487, 0.838, 0.969, 1.182, 1.698, 1.999, 2.257, 
    2.064, 2.358, 2.982, 2.866, 2.980, 3.228, 3.307, 3.398
]

# --- Plotting the Results ---

# Set up the plot style for a professional look
plt.style.use('seaborn-v0_8-whitegrid')
fig, ax = plt.subplots(figsize=(12, 7))

# Plot the Artemisia server data
ax.plot(nops, artemisia_data, marker='s', linestyle='--', color='r', 
        label='Artemisia Server Performance')

# --- Annotation to Highlight the Key Finding ---
# This is the most important part of the plot for your report.
# It points out the "step" that indicates the fetch width.
annotation_text = 'The cost to add the 4th NOP is small,\nindicating a fetch block size of 4.'
ax.annotate(annotation_text, 
            xy=(4, 0.969),           # The point to annotate (N=4)
            xytext=(5, 0.2),         # Where to place the text
            arrowprops=dict(facecolor='black', shrink=0.05, width=1, headwidth=8),
            fontsize=11,
            bbox=dict(boxstyle="round,pad=0.5", fc="yellow", ec="k", lw=1, alpha=0.7))


# --- Formatting the Plot ---

# Set titles and labels
ax.set_title('Artemisia Server: True Fetch Width Measurement', fontsize=16, fontweight='bold')
ax.set_xlabel('Number of NOPs per Block', fontsize=12)
ax.set_ylabel('Time per NOP Block (nanoseconds)', fontsize=12)

# Set the x-axis to have integer ticks for clarity
ax.set_xticks(nops)

# Add a legend
ax.legend(fontsize=11)

# Ensure the layout is clean and nothing is cut off
plt.tight_layout()

# Save the plot to a high-resolution file
output_filename = 'artemisia_fetch_width_plot.png'
plt.savefig(output_filename, dpi=300)

print(f"Plot successfully saved to '{output_filename}'")
