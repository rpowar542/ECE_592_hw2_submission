import matplotlib.pyplot as plt
import io
import csv

# --- Data from the Artemisia Server L1 DTLB Associativity Test ---
# Stride: 8192 bytes
raw_data = """
# Testing TLB Associativity
# Page Size: 4096 bytes, Stride: 8192 bytes
Ways, Avg Latency (cycles)
1,7.28292
2,7.15982
3,7.16008
4,7.23836
5,7.15924
6,7.25708
7,7.15878
8,7.16024
9,7.25074
10,7.15956
11,7.16052
12,7.28362
13,23.0944
14,22.9792
15,23.0488
16,23.1081
17,23.0758
18,23.047
19,23.0707
20,23.044
21,23.4639
22,23.1298
23,22.9765
24,22.9679
25,22.9755
26,23.0417
27,22.9868
28,23.0983
29,23.0512
30,22.9799
31,23.1589
32,22.9983
"""

def parse_data(raw_text):
    """Parses the raw benchmark output into lists of ways and latencies."""
    ways = []
    latencies = []
    f = io.StringIO(raw_text)
    reader = csv.reader(f)
    
    for row in reader:
        # Skip header/comment lines
        if not row or row[0].strip().startswith('#') or 'Ways' in row[0]:
            continue
        try:
            ways.append(int(row[0]))
            latencies.append(float(row[1]))
        except (ValueError, IndexError):
            continue
            
    return ways, latencies

def plot_associativity(ways, latencies):
    """Generates, saves, and displays an annotated plot of TLB associativity."""
    
    plt.style.use('seaborn-v0_8-whitegrid')
    fig, ax = plt.subplots(figsize=(10, 7))

    # Plot the primary data
    ax.plot(ways, latencies, marker='o', linestyle='-', label='Measured Latency')

    # --- Annotations to highlight the associativity finding ---
    # Highlight the jump point with a vertical line
    ax.axvline(x=12.5, color='red', linestyle='--', linewidth=2, label='Capacity Miss at 13 Ways')

    # Add text to explain the findings
    ax.text(6, 15, 'L1 DTLB Hit\n(~7.2 cycles)', horizontalalignment='center', fontsize=12, color='darkgreen', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(22, 15, 'L1 Miss, L2 Hit\n(~23 cycles)', horizontalalignment='center', fontsize=12, color='darkorange', bbox=dict(facecolor='white', alpha=0.5))

    # --- Plot Styling ---
    ax.set_title('Artemisia L1 DTLB Associativity Test', fontsize=16)
    ax.set_xlabel('Number of Ways Accessed in a Single TLB Set', fontsize=12)
    ax.set_ylabel('Average Access Latency (CPU Cycles)', fontsize=12)
    ax.legend(loc='upper left')
    
    ax.grid(True, which="both", linestyle='--', linewidth=0.5)
    
    # Set axis limits to focus on the interesting data range
    ax.set_xlim(0, max(ways) + 1)
    ax.set_ylim(0, max(latencies) * 1.1)

    plt.tight_layout()
    
    # --- SAVE THE PLOT TO A FILE ---
    output_filename = 'tlb_assoc_l1_artemisia.png'
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    print(f"Plot successfully saved as '{output_filename}'")

if __name__ == '__main__':
    ways, latencies = parse_data(raw_data)
    if ways and latencies:
        plot_associativity(ways, latencies)
    else:
        print("Could not parse any valid data.")

    
