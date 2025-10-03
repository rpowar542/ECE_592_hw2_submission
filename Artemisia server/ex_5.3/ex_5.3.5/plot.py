import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

def plot_latency_heatmap(csv_file='ex_5.3.5_g.csv'):
    """
    Reads memory latency data from a CSV file and generates a heatmap.

    Args: 
    """
    try:
        # Read the data from the CSV file using pandas
        df = pd.read_csv(csv_file)
    except FileNotFoundError:
        print(f"Error: The file '{csv_file}' was not found.")
        print("Please make sure your data is saved in a file with that name.")
        return

    # Pivot the data to create a 2D grid suitable for a heatmap.
    # Rows will be ArraySize, Columns will be Stride, and the values will be Latency.
    heatmap_data = df.pivot_table(index='ArraySize(KB)', columns='Stride(Bytes)', values='Latency(cycles)')

    # --- Create the Plot ---
    fig, ax = plt.subplots(figsize=(14, 10))

    # Use pcolormesh to create the heatmap. We use a logarithmic color scale (LogNorm)
    # to better visualize the large range of latency values.
    im = ax.pcolormesh(
        heatmap_data.columns,
        heatmap_data.index,
        heatmap_data.values,
        shading='auto',
        cmap='viridis',
        norm=plt.cm.colors.LogNorm(vmin=heatmap_data.min().min(), vmax=heatmap_data.max().max())
    )

    # Set logarithmic scales for both axes, as the sizes and strides are powers of 2
    ax.set_xscale('log')
    ax.set_yscale('log')

    # Add a color bar to show the latency scale
    cbar = fig.colorbar(im, ax=ax)
    cbar.set_label('Latency (cycles) - Log Scale', rotation=270, labelpad=20, fontsize=12)

    # --- Formatting and Labels ---
    ax.set_title('Memory Access Latency vs. Array Size and Stride', fontsize=16, pad=20)
    ax.set_xlabel('Stride (Bytes)', fontsize=12, labelpad=15)
    ax.set_ylabel('Array Size (KB)', fontsize=12, labelpad=15)

    # Set ticks to be powers of 2 for better readability on a log scale
    ax.xaxis.set_major_formatter(plt.FuncFormatter(lambda val, pos: f'{int(val)}'))
    ax.yaxis.set_major_formatter(plt.FuncFormatter(lambda val, pos: f'{int(val)}'))

    plt.tight_layout()
    
    # Save the plot to a file and show it
    plt.savefig('latency_heatmap.png', dpi=300)
    print("Saved plot to latency_heatmap.png")


if __name__ == '__main__':
    # You can either create a dummy file for testing, or use your actual data file.
    # For this script to work, you must have a 'latency_map.csv' file in the same directory.
    plot_latency_heatmap()
    
