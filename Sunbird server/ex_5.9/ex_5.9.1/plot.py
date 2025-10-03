import matplotlib.pyplot as plt
import numpy as np

# --- Data from Your Sunbird Benchmark ---

# The x-axis: Number of NOPs from 1 to 16
nops = np.arange(1, 17)

# The y-axis: Your measured time per NOP block
sunbird_data = [
    0.105, 0.202, 0.302, 0.403, 0.503, 0.603, 0.704, 0.804, 
    0.904, 1.005, 1.105, 1.205, 1.306, 1.406, 1.506, 1.607
]

# --- Plotting the Results ---

# Set up the plot style for a professional look
plt.style.use('seaborn-v0_8-whitegrid')
fig, ax = plt.subplots(figsize=(12, 7))

# Plot the Sunbird server data
ax.plot(nops, sunbird_data, marker='o', linestyle='-', color='b', 
        label='Sunbird Server Performance')

# --- MODIFIED ANNOTATION ---
# This new annotation explains how we INFER the fetch width from the retirement limit.
annotation_text = (
    'This perfectly straight line shows a constant cost of ~0.1 ns per NOP.\n'
    'This reveals a back-end limit (Retirement Width) of 4 instructions/cycle.\n'
    'From this, we infer the Fetch Width is also 4 for a balanced design.'
)
ax.annotate(annotation_text, 
            xy=(8, 0.804),           # Point to the middle of the linear trend
            xytext=(1, 1.2),         # Where to place the text
            arrowprops=dict(facecolor='black', shrink=0.05, width=1, headwidth=8),
            fontsize=11,
            bbox=dict(boxstyle="round,pad=0.5", fc="cyan", ec="k", lw=1, alpha=0.6))

# --- Formatting the Plot ---

# Set titles and labels
ax.set_title('Sunbird Server: Inferring Fetch Width from Retirement Limit', fontsize=16, fontweight='bold')
ax.set_xlabel('Number of NOPs per Block', fontsize=12)
ax.set_ylabel('Time per NOP Block (nanoseconds)', fontsize=12)

# Set the x-axis to have integer ticks for clarity
ax.set_xticks(nops)

# Add a legend
ax.legend(fontsize=11)

# Ensure the layout is clean
plt.tight_layout()

# Save the plot to a high-resolution file
output_filename = 'sunbird_inferred_fetch_width_plot.png'
plt.savefig(output_filename, dpi=300)

print(f"Plot successfully saved to '{output_filename}'")

