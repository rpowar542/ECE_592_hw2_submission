import matplotlib.pyplot as plt
import numpy as np

def plot_updated_cache_benchmark_to_file():
    """
    Generates bar charts for the updated CPU cache latency and miss penalty data,
    and saves the output to an image file.
    """
    # --- Updated Data from the new microbenchmark ---
    latency_labels = ['L1 Hit', 'L2 Hit', 'L3 Hit', 'Memory Hit']
    # New latency values
    latency_values = [17.72, 48.59, 215.49, 870.12]
    
    penalty_labels = ['L1 Miss Penalty\n(L2 Hit)', 'L2 Miss Penalty\n(L3 Hit)', 'L3 Miss Penalty\n(Mem Hit)']
    # New miss penalty values
    penalty_values = [30.86, 166.90, 654.63]

    # --- Plotting Configuration ---
    # Use a style for better aesthetics
    plt.style.use('seaborn-v0_8-darkgrid') 
    
    # Create a figure and a set of subplots (1 row, 2 columns)
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 7))
    fig.suptitle('HPC Multi-Level Cache Latency Benchmark (Updated)', fontsize=18, fontweight='bold')

    # --- Chart 1: Memory Access Latency ---
    colors_latency = ['#4BC0C0', '#36A2EB', '#FFCE56', '#FF6384']
    bars1 = ax1.bar(latency_labels, latency_values, color=colors_latency)
    
    ax1.set_title('Memory Access Latency', fontsize=14)
    ax1.set_ylabel('CPU Cycles (Logarithmic Scale)', fontsize=12)
    # Using a log scale to better visualize the vast differences
    ax1.set_yscale('log')
    ax1.grid(True, which='both', linestyle='--', linewidth=0.5)
    
    # Add data labels on top of the bars
    ax1.bar_label(bars1, fmt='%.2f')

    # --- Chart 2: Estimated Miss Penalties ---
    colors_penalty = ['#9966FF', '#FF9F40', '#C9CBCF']
    bars2 = ax2.bar(penalty_labels, penalty_values, color=colors_penalty)

    ax2.set_title('Estimated Miss Penalties', fontsize=14)
    ax2.set_ylabel('CPU Cycles', fontsize=12)
    ax2.grid(True, which='major', linestyle='--', linewidth=0.5)

    # Add data labels on top of the bars
    ax2.bar_label(bars2, fmt='%.2f')

    # --- Save the plot to a file ---
    output_filename = 'cache_benchmark_plot_updated.png'
    plt.tight_layout(rect=[0, 0, 1, 0.96])
    
    plt.savefig(output_filename, dpi=300, bbox_inches='tight') 
    
    # Close the plot to free up memory
    plt.close()

    print(f"Plot successfully saved as '{output_filename}'")


if __name__ == '__main__':
    # To run this script, you need to have matplotlib installed.
    # You can install it via pip: pip install matplotlib
    plot_updated_cache_benchmark_to_file()
