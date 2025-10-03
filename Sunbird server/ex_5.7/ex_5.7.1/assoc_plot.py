import matplotlib.pyplot as plt
import io
import csv

# --- Data from the Sunbird Server L1 DTLB Associativity Test ---
# Stride: 8192 bytes
raw_data = """
# Testing TLB Associativity
# Page Size: 4096 bytes, Stride: 8192 bytes
Ways, Avg Latency (cycles)
1,5.8831
2,5.8832
3,6.1422
4,5.88295
5,5.55695
6,5.55625
7,5.92985
8,5.55635
9,6.66975
10,7.4113
11,13.5367
12,16.1737
13,15.7926
14,15.8687
15,15.875
16,15.7922
17,16.1146
18,15.0043
19,15.1067
20,15.1606
21,15.0038
22,15.1104
23,15.0982
24,15.0032
25,15.3572
26,14.2901
27,14.36
28,14.2908
29,14.2901
30,14.3751
31,14.2903
32,14.7455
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
    ax.plot(ways, latencies, marker='o', linestyle='-', color='orangered', label='Measured Latency')

    # --- Annotations to highlight the associativity finding ---
    # Highlight the jump point with a vertical line
    ax.axvline(x=10.5, color='red', linestyle='--', linewidth=2, label='Miss at 11 Ways')

    # Add text to explain the findings
    ax.text(5, 10, 'L1 DTLB Hit\n(~5.9 cycles)', horizontalalignment='center', fontsize=12, color='darkgreen', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(21, 10, 'L1 Miss, L2 Hit\n(~15 cycles)', horizontalalignment='center', fontsize=12, color='darkorange', bbox=dict(facecolor='white', alpha=0.5))

    # --- Plot Styling ---
    ax.set_title('Sunbird L1 DTLB Associativity Test', fontsize=16)
    ax.set_xlabel('Number of Ways Accessed in a Single TLB Set', fontsize=12)
    ax.set_ylabel('Average Access Latency (CPU Cycles)', fontsize=12)
    ax.legend(loc='upper left')
    
    ax.grid(True, which="both", linestyle='--', linewidth=0.5)
    
    # Set axis limits
    ax.set_xlim(0, max(ways) + 1)
    ax.set_ylim(0, max(latencies) * 1.1)

    plt.tight_layout()
    
    # --- SAVE THE PLOT TO A FILE ---
    output_filename = 'tlb_assoc_l1_sunbird.png'
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    print(f"Plot successfully saved as '{output_filename}'")


if __name__ == '__main__':
    ways, latencies = parse_data(raw_data)
    if ways and latencies:
        plot_associativity(ways, latencies)
    else:
        print("Could not parse any valid data.")