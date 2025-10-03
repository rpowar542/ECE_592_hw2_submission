import matplotlib.pyplot as plt
import io
import csv

# --- Data from the Sunbird Server L2 STLB Associativity Test ---
# Stride: 16384 bytes
raw_data = """
# Testing TLB Associativity
# Page Size: 4096 bytes, Stride: 16384 bytes
Ways, Avg Latency (cycles)
1,6.25125
2,6.48688
3,6.40521
4,5.8836
5,5.8838
6,6.0006
7,5.8829
8,5.8833
9,7.05985
10,16.8461
11,17.7462
12,17.8101
13,17.1579
14,16.8022
15,16.7888
16,16.7733
17,20.0505
18,23.311
19,25.4013
20,26.4182
21,26.4255
22,26.6575
23,26.5485
24,25.615
25,25.1095
26,25.1783
27,25.114
28,25.0907
29,25.1114
30,24.17
31,23.9044
32,23.9035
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
    # Highlight the final jump point
    ax.axvline(x=16.5, color='darkred', linestyle='--', linewidth=2, label='L2 Miss at 17 Ways (8-way assoc.)')
    
    # Add text annotations for each performance region
    ax.text(5, 12, 'L1 DTLB Hit\n(~6.2 cycles)', horizontalalignment='center', fontsize=12, color='darkgreen', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(13, 12, 'L1 Miss, L2 Hit\n(~17 cycles)', horizontalalignment='center', fontsize=12, color='darkorange', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(24.5, 20, 'Page Walk\n(>20 cycles)', horizontalalignment='center', fontsize=12, color='darkred', bbox=dict(facecolor='white', alpha=0.5))

    # --- Plot Styling ---
    ax.set_title('Sunbird L2 STLB Associativity Test (8-way)', fontsize=16)
    ax.set_xlabel('Number of Ways Accessed in a Single TLB Set', fontsize=12)
    ax.set_ylabel('Average Access Latency (CPU Cycles)', fontsize=12)
    ax.legend(loc='upper left')
    
    ax.grid(True, which="both", linestyle='--', linewidth=0.5)
    
    ax.set_xlim(0, max(ways) + 1)
    ax.set_ylim(0, max(latencies) * 1.2)

    plt.tight_layout()
    
    # --- SAVE THE PLOT TO A FILE ---
    output_filename = 'tlb_assoc_l2_sunbird.png'
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    print(f"Plot successfully saved as '{output_filename}'")
    


if __name__ == '__main__':
    ways, latencies = parse_data(raw_data)
    if ways and latencies:
        plot_associativity(ways, latencies)
    else:
        print("Could not parse any valid data.")