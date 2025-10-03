import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as mticker
import io

# The data provided is stored in a multi-line string.
data = """Stride (Bytes),Latency (ns)
1,0.772587
2,0.96405
4,0.855611
8,1.06584
16,1.7163
32,3.31128
64,6.44816
128,7.25035
256,7.749
512,6.72376

"""

# Use io.StringIO to read the string data into a pandas DataFrame.
df = pd.read_csv(io.StringIO(data))

# Create a figure and axes object with a dark background
fig, ax = plt.subplots(figsize=(10, 6))
fig.patch.set_facecolor('#1e2124')
ax.set_facecolor('#1e2124')

# Set the X-axis to a log scale with base 2.
ax.set_xscale('log', base=2)

# Plot the data with a thicker, solid line and a teal color.
ax.plot(df['Stride (Bytes)'], df['Latency (ns)'], color='#008B8B', linewidth=3)

# --- NEW: Add labels to the axes ---
# The color is set to 'lightgray' to match the rest of the text.
ax.set_xlabel("Stride (Bytes)", color='lightgray', fontsize=12)
ax.set_ylabel("Latency (ns)", color='lightgray', fontsize=12)

# --- Style the plot to match the dark theme example ---

# Set the spines (borders) to a light color.
ax.spines['top'].set_visible(False)
ax.spines['right'].set_visible(False)
ax.spines['left'].set_color('lightgray')
ax.spines['bottom'].set_color('lightgray')

# Set the x-axis ticks to match the exact stride values.
ax.set_xticks(df['Stride (Bytes)'])

# Format the tick labels to be plain numbers instead of scientific notation.
ax.xaxis.set_major_formatter(mticker.ScalarFormatter())
ax.yaxis.set_major_formatter(mticker.ScalarFormatter())

# Customize tick parameters for a minimalist appearance with light text.
ax.tick_params(axis='x', colors='lightgray', length=0, pad=8)
ax.tick_params(axis='y', colors='lightgray', length=0, pad=8)

# Set the y-axis limits and add a light gray horizontal grid.
ax.set_ylim(0, 8)
ax.grid(axis='y', color='#404040', linestyle='-', linewidth=1)

# Ensure the layout is tight.
plt.tight_layout()

# Save the plot to a PNG file.
plt.savefig('labeled_latency_graph.png', facecolor=fig.get_facecolor())

print("Labeled graph saved as labeled_latency_graph.png")
