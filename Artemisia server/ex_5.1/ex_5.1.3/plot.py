import matplotlib.pyplot as plt
import numpy as np

# --- Data ---
# Define the test categories and their corresponding execution times in ms
categories = ['Predictable (Sorted)', 'Unpredictable (Shuffled)']
times = [2, 21]
colors = ['#5cb85c', '#d9534f'] # Green for good, Red for bad

# --- Plotting ---
# Create a figure and axes for the plot
fig, ax = plt.subplots(figsize=(8, 6))

# Create the bar chart with specified colors and width
bars = ax.bar(categories, times, color=colors, width=0.5)

# --- Styling and Labels ---
# Set the title and axis labels
ax.set_ylabel('Time (ms)', fontsize=12)
ax.set_title('Impact of Branch Prediction on Performance', fontsize=15, fontweight='bold')
ax.tick_params(axis='x', labelsize=11)

# Set the y-axis limit to give some space above the tallest bar
ax.set_ylim(0, max(times) * 1.25)

# Add the time value on top of each bar
for bar in bars:
    yval = bar.get_height()
    # Format the text to include "ms"
    ax.text(bar.get_x() + bar.get_width()/2.0, yval + 0.5, f'{yval} ms',
            ha='center', va='bottom', fontsize=12, fontweight='bold')

# --- Clean up the appearance ---
# Remove the top and right border lines (spines)
ax.spines['top'].set_visible(False)
ax.spines['right'].set_visible(False)

# Add a light horizontal grid for easier value reading
ax.yaxis.grid(True, linestyle='--', which='major', color='grey', alpha=0.7)
ax.set_axisbelow(True) # Ensure the grid is drawn behind the bars

# Adjust layout to make sure everything fits
plt.tight_layout()

# Save the plot to a file
plt.savefig('branch_prediction_performance.png')

print("Plot saved as branch_prediction_performance.png")
