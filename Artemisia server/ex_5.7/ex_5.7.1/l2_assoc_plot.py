import matplotlib.pyplot as plt
import io
import csv

# --- Data from the Artemisia Server L2 STLB Associativity Test ---
# Stride: 131072 bytes
raw_data = """
# Testing TLB Associativity
# Page Size: 4096 bytes, Stride: 131072 bytes
Ways, Avg Latency (cycles)
1,7.24388
2,7.33646
3,7.1728
4,7.18682
5,7.23256
6,7.18656
7,7.32094
8,7.16612
9,7.22264
10,7.3662
11,7.18848
12,7.15988
13,23.0781
14,23.0409
15,23.1113
16,23.1168
17,86.398
18,87.6954
19,103.157
20,116.979
21,128.382
22,136.146
23,144.276
24,166.924
25,161.121
26,160.92
27,158.009
28,157.156
29,156.942
30,158.088
31,157.034
32,159.09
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
    # Highlight the final jump point
    ax.axvline(x=16.5, color='darkred', linestyle='--', linewidth=2, label='L2 Miss at 17 Ways (16-way assoc.)')
    
    # Add text annotations for each performance region
    ax.text(6, 50, 'L1 DTLB Hit\n(~7.2 cycles)', horizontalalignment='center', fontsize=12, color='darkgreen', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(14.5, 50, 'L1 Miss, L2 Hit\n(~23 cycles)', horizontalalignment='center', fontsize=12, color='darkorange', bbox=dict(facecolor='white', alpha=0.5))
    ax.text(24.5, 100, 'Page Walk\n(>86 cycles)', horizontalalignment='center', fontsize=12, color='darkred', bbox=dict(facecolor='white', alpha=0.5))

    # --- Plot Styling ---
    ax.set_title('Artemisia L2 STLB Associativity Test (16-way)', fontsize=16)
    ax.set_xlabel('Number of Ways Accessed in a Single TLB Set', fontsize=12)
    ax.set_ylabel('Average Access Latency (CPU Cycles)', fontsize=12)
    ax.legend(loc='upper left')
    
    ax.grid(True, which="both", linestyle='--', linewidth=0.5)
    
    ax.set_xlim(0, max(ways) + 1)
    ax.set_ylim(0, max(latencies) * 1.1)

    plt.tight_layout()
    
    # --- SAVE THE PLOT TO A FILE ---
    output_filename = 'tlb_assoc_l2_artemisia.png'
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    print(f"Plot successfully saved as '{output_filename}'")
    

if __name__ == '__main__':
    ways, latencies = parse_data(raw_data)
    if ways and latencies:
        plot_associativity(ways, latencies)
    else:
        print("Could not parse any valid data.")