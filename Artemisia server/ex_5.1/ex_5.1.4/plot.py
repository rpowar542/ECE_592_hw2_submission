import matplotlib.pyplot as plt
import numpy as np

# --- Your Data ---
# Define the categories and their corresponding values
categories = ['Dependent Chain', 'Independent Chain']
values = [6.16017, 4.61911]

# --- Plotting ---
# Create a figure and a set of subplots
fig, ax = plt.subplots(figsize=(8, 6))

# Create the bar chart
bars = ax.bar(categories, values, color=['#4A90E2', '#50E3C2'], width=0.5)

# --- Styling and Labels ---
# Set the title and labels for the axes
ax.set_ylabel('Cycles / Instruction')
ax.set_title('Comparison of Instruction Chain Performance', fontsize=14, fontweight='bold')

# Set the y-axis to start from zero to avoid misinterpretation
ax.set_ylim(0, max(values) * 1.2) # Add 20% padding to the top

# Add the data values on top of the bars for clarity
for bar in bars:
    yval = bar.get_height()
    ax.text(bar.get_x() + bar.get_width()/2.0, yval + 0.1, f'{yval:.2f}',
            ha='center', va='bottom', fontsize=11)

# Remove the top and right spines for a cleaner look
ax.spines['top'].set_visible(False)
ax.spines['right'].set_visible(False)
ax.spines['left'].set_linewidth(0.5)
ax.spines['bottom'].set_linewidth(0.5)

# Add a light grid on the y-axis
ax.yaxis.grid(True, linestyle='--', which='major', color='grey', alpha=0.5)
ax.set_axisbelow(True) # Ensure grid is behind bars

# Ensure the layout is tight
plt.tight_layout()

# Save the plot to a file
plt.savefig('instruction_cycles_comparison.png')

print("Plot saved as instruction_cycles_comparison.png")
