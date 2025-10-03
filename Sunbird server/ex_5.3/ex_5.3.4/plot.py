import matplotlib.pyplot as plt
import numpy as np

def plot_llc_inclusivity_test_updated():
    """
    Generates a bar chart to visualize the updated results of an LLC 
    inclusivity test and saves the output to a PNG image file.
    """
    # --- Updated data from the new LLC inclusivity test ---
    labels = [
        'Baseline\nMain Memory (Miss)', 
        'Baseline\nL3 Cache (Hit)', 
        'Median Re-access\nafter LLC Eviction'
    ]
    # New values from your test
    values = [570, 40, 116]
    # New decision threshold
    decision_threshold = 305

    # --- Plotting Configuration ---
    plt.style.use('seaborn-v0_8-darkgrid')
    fig, ax = plt.subplots(figsize=(10, 8))
    
    # Set the main title for the plot
    fig.suptitle('LLC Inclusivity Test Results (Updated)', fontsize=18, fontweight='bold')
    ax.set_title('Comparing Re-access Time to Baselines', fontsize=14)

    # --- Create the Bar Chart ---
    colors = ['#FF6384', '#4BC0C0', '#FFCE56']
    bars = ax.bar(labels, values, color=colors, zorder=2) # zorder=2 to draw bars in front of grid
    
    # Add a horizontal line for the decision threshold
    ax.axhline(
        y=decision_threshold, 
        color='#36A2EB', 
        linestyle='--', 
        linewidth=2, 
        label=f'Decision Threshold ({decision_threshold} cycles)'
    )
    
    # --- Styling and Labels ---
    # Use a logarithmic scale to properly visualize the wide range of values
    ax.set_yscale('log')
    ax.set_ylabel('CPU Cycles (Logarithmic Scale)', fontsize=12)
    ax.grid(True, which='both', linestyle='--', linewidth=0.5, axis='y')

    # Add data labels on top of each bar
    ax.bar_label(bars, fmt='%.0f cycles')
    
    # Add a legend to explain the threshold line
    ax.legend(fontsize=12)
    
    # --- Save the plot to a file ---
    output_filename = 'llc_inclusivity_test_updated.png'
    plt.tight_layout(rect=[0, 0.03, 1, 0.95]) # Adjust layout to make space for suptitle
    
    # Save the figure
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    
    # Close the plot to free up memory
    plt.close()
    
    print(f"Plot successfully saved as '{output_filename}'")


if __name__ == '__main__':
    # You need matplotlib installed to run this script:
    # pip install matplotlib
    plot_llc_inclusivity_test_updated()
