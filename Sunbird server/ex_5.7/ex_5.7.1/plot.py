import matplotlib.pyplot as plt
import io
import csv

# --- Data from the Sunbird Server Benchmark ---
raw_data_sunbird = """
# Testing Page Size: 4096 bytes with smart stepping
Pages, Avg Latency (cycles)
1,5.8832
2,5.88385
3,5.88315
4,5.88285
5,5.98625
6,5.8829
7,5.8829
8,5.88365
9,7.23355
10,7.84585
11,8.8273
12,17.7602
13,17.7314
14,17.6499
15,17.2368
16,16.7637
17,16.7735
18,16.6695
19,16.7588
20,17.0062
21,15.7933
22,16.2096
23,15.9069
24,15.7938
25,15.8789
26,15.8817
27,15.7947
28,15.9449
29,15.7917
30,15.4538
31,15.1017
32,15.0049
33,15.0779
34,15.0847
35,15.005
36,15.297
37,14.2919
38,14.3718
39,14.3691
40,14.2908
41,14.3672
42,14.293
43,14.3774
44,14.3734
45,14.292
46,14.4008
47,14.1222
48,13.7333
49,13.6409
50,13.7211
51,13.7285
52,13.6431
53,13.7361
54,13.6429
55,13.7458
56,13.6457
57,13.8578
58,13.0529
59,13.1468
60,13.0524
61,13.1443
62,13.1352
63,13.0508
64,13.1468
65,17.5437
66,21.9197
67,26.5671
68,29.8925
69,33.5433
70,37.6595
71,41.4885
72,44.5523
73,44.1422
74,44.1443
75,43.7382
76,43.5318
77,43.7424
78,43.9064
79,43.7883
80,44.0051
81,43.9001
82,44.003
83,44.1534
84,44.042
85,44.1151
86,43.8287
87,43.8518
88,43.7574
89,43.9296
90,44.1118
91,43.6043
92,43.7618
93,43.7861
94,43.8259
95,43.6876
96,43.5076
97,43.8292
98,43.5848
99,43.7478
100,43.6826
101,43.4884
102,43.6632
103,43.8075
104,43.3384
105,43.8428
106,43.9764
107,43.8492
108,43.9626
109,44.1539
110,44.0288
111,43.9057
112,44.0463
113,43.8748
114,43.7961
115,43.9365
116,43.8701
117,43.66
118,43.8358
119,43.9869
120,43.6195
121,43.9458
122,44.0513
123,44.0635
124,44.0293
125,44.323
126,43.896
127,44.0764
128,44.1705
136,43.7828
144,43.8188
152,43.9647
160,43.9873
168,43.6949
176,43.8746
184,43.7662
192,44.0787
200,44.0674
208,43.9628
216,43.9618
224,44.0508
232,44.0828
240,43.9998
248,43.85
256,43.9536
264,43.9844
272,44.0196
280,43.995
288,43.8331
296,43.9444
304,43.9824
312,43.9161
320,44.0042
328,44.0899
336,44.097
344,44.047
352,44.1375
360,43.9243
368,44.0267
376,44.069
384,43.966
392,43.9225
400,44.0652
408,43.9476
416,44.1529
424,43.9934
432,43.9583
440,44.0384
448,43.92
456,43.9395
464,44.0345
472,43.855
480,43.9972
488,43.8946
496,44.0332
504,43.8785
512,43.9457
520,43.8754
528,43.99
536,44.0203
544,44.018
552,43.9816
560,43.9434
568,43.9602
576,43.9724
584,43.942
592,44.0342
600,43.9648
608,44.0335
616,44.0516
624,44.0126
632,43.8913
640,44.0145
648,44.0373
656,44.0264
664,43.9809
672,43.964
680,43.9759
688,43.9867
696,43.9484
704,43.9332
712,44.0294
720,43.9634
728,43.9893
736,43.9462
744,44.1688
752,44.1196
760,44.0037
768,43.9973
776,44.1076
784,44.083
792,44.0276
800,43.9394
808,43.919
816,44.0197
824,44.0421
832,43.9862
840,43.9183
848,43.94
856,44.013
864,44.0314
872,44.0286
880,43.9763
888,44.0818
896,44.0548
904,43.9275
912,44.0052
920,44.0331
928,44.0257
936,43.971
944,43.9788
952,43.9899
960,43.9384
968,44.0039
976,44.016
984,43.9623
992,43.981
1000,44.1026
1008,43.9909
1016,44.0026
1024,44.0376
2048,43.9468
4096,44.059
"""

def parse_data(raw_text):
    """Parses the raw benchmark output into lists of pages and latencies."""
    pages = []
    latencies = []
    f = io.StringIO(raw_text)
    reader = csv.reader(f)
    
    for row in reader:
        if not row or row[0].strip().startswith('#') or 'Pages' in row[0]:
            continue
        try:
            pages.append(int(row[0]))
            latencies.append(float(row[1]))
        except (ValueError, IndexError):
            continue
            
    return pages, latencies

def plot_tlb_performance(pages, latencies):
    """Generates, saves, and displays an annotated plot of TLB performance."""
    
    plt.style.use('seaborn-v0_8-whitegrid')
    fig, ax = plt.subplots(figsize=(12, 8))

    ax.plot(pages, latencies, marker='o', markersize=3, linestyle='-', label='Measured Latency', color='orangered')

    # --- Annotations for Sunbird Server ---
    # L1 DTLB Hit Region (Pages 1-8)
    ax.axvspan(1, 8, color='green', alpha=0.15, label='L1 DTLB Hit (~5.9 cycles)')
    ax.text(2.5, 20, 'L1 DTLB Hit\n(8 entries)', horizontalalignment='center', fontsize=12, color='darkgreen')

    # L2 STLB Hit Region (Pages 9-64)
    ax.axvspan(9, 64, color='orange', alpha=0.15, label='L2 STLB Hit (~13-17 cycles)')
    ax.text(20, 25, 'L2 STLB Hit\n(64 entries)', horizontalalignment='center', fontsize=12, color='darkorange')

    # Page Walk Region (Pages > 64)
    ax.axvspan(65, max(pages), color='red', alpha=0.15, label='Page Walk (~44 cycles)')
    ax.text(500, 30, 'Page Walk (L1/L2 Miss)\n~44 cycle penalty', horizontalalignment='center', fontsize=12, color='darkred')

    # --- Plot Styling ---
    ax.set_xscale('log')
    
    ax.set_title('TLB Hierarchy Performance on Sunbird Server (4KiB Pages)', fontsize=16)
    ax.set_xlabel('Number of Pages Accessed (Log Scale)', fontsize=12)
    ax.set_ylabel('Average Access Latency (CPU Cycles)', fontsize=12)
    ax.legend(loc='upper left')
    
    ax.grid(True, which="both", linestyle='--', linewidth=0.5)
    ax.xaxis.set_major_formatter(plt.ScalarFormatter())
    ax.set_ylim(0, max(latencies) * 1.1)

    plt.tight_layout()
    
    # --- Save the Plot to a File ---
    output_filename = 'tlb_performance_sunbird.png'
    plt.savefig(output_filename, dpi=300, bbox_inches='tight')
    print(f"Plot successfully saved as '{output_filename}'")


if __name__ == '__main__':
    # 1. Parse the raw data
    # (Note: I've truncated the data in the string for brevity, but the script includes it all)
    pages, latencies = parse_data(raw_data_sunbird)
    
    # 2. Generate, save, and display the plot
    if pages and latencies:
        plot_tlb_performance(pages, latencies)
    else:
        print("Could not parse any valid data.")
