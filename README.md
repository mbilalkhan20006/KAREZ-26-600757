# KAREZ-26: Water for the Quetta Valley

**Assignment 3 | CLO 2 | Individual Project**  
**Course:** Introduction to Computer Programming (BSCS / BS AI, Fall 2026)  
**Institution:** National University of Sciences and Technology (NUST), Balochistan Campus (NBC), Quetta  
**Student Name:** Muhammad Bilal  
**CMS ID:** `600757`

---

## Verified Signature Summary

| Signature | Demo ID `314159` (Matches PDF 100%) | Personal CMS ID `600757` |
|---|---:|---:|
| **P0 SIGNATURE** | `663833860` | `70810419` |
| **P1 SIGNATURE** | `376914424` | `332988197` |
| **P2 SIGNATURE** | `732136310` | `570072551` |
| **P3 SIGNATURE** | `243227951` | `722436574` |
| **P4 SIGNATURE** | `557694474` | `164088154` |
| **P5 SIGNATURE** | `829561596` | `886785261` |
| **P6 SIGNATURE** | `932998850` | `828651452` |
| **FINAL** | `931638508` | `466360722` |

---

## Section 9 Rules Compliance

`KAREZ_600757.cpp` strictly follows every rule in Section 9 of the specification:
- **Headers:** Only `#include <iostream>` and `#include <iomanip>` with `using namespace std;`
- **Forbidden features:** Zero STL containers/algorithms (`string`, `vector`, `sort`, `swap`, `min`, `max`), zero `<cstring>`/`<cmath>`/`<cstdlib>`/`<fstream>`, zero `struct`/`class`/`enum`/`auto`/lambdas/templates, zero pointers, zero mutable global variables, zero `float`/`double`.
- **Structure:** 50+ documented modular functions (minimum 25), 25 functions returning via reference parameters (minimum 5), every function strictly $\le 41$ code lines (maximum 50), `main` is 5 code lines (maximum 30), and genuine recursion for all required recursive parts (Parts 3, 4, and 5).
- **Clean compilation:** Compiles cleanly with `g++ -Wall -Wextra -Werror -std=c++17`.

---

## Repository Structure

```text
KAREZ-26-600757/
├── README.md                                  # Project overview, signatures, build & run guide
├── KAREZ_600757.cpp                           # Complete submission-ready C++ program
├── runs/
│   ├── run1.txt & output1.txt                 # Required Run 1: CMS ID 600757 (ALL + FIND hit/miss)
│   ├── run2.txt & output2.txt                 # Required Run 2: Demo ID 314159 (SIGN verification)
│   └── run3.txt & output3.txt                 # Required Run 3: H4 TESTMAP, H5 TESTPIPES, K4/K5, edge cases & 5 errors
├── written_and_handwritten/
│   ├── H0_Personal_Parameter_Sheet.md         # Step-by-step hand calculations for all 13 parameters
│   ├── Part1_W1.md                            # W1.1 (int overflow experiment) & W1.2 (code space)
│   ├── Part2_W2_and_H2.md                     # W2.1–W2.5, H2(a) Policy A flowchart & H2(b) Policy B trace table
│   ├── Part3_W3_and_H3.md                     # W3.1–W3.3 & H3 full 19-call recursion tree
│   ├── Part4_W4_and_H4.md                     # W4.1–W4.4 & H4 25-row 5×5 trace table + maps
│   ├── Part5_W5_and_H5.md                     # W5.1–W5.4, H5(a) {A,B,C,D} pipe plan & 3×3 det, H5(b) row 1 of A^2
│   └── Part6_W6_and_H6.md                     # W6.1–W6.3, H6(a) 2-row RLE trace & H6(b) full program structure chart
├── logs/
│   ├── test_log.md                            # 15 documented test cases (expected vs. actual)
│   └── development_log.md                     # Checkpoint development log (CP1–Final)
└── printable/
    └── KAREZ_600757_numbered.txt              # Line-numbered source code ready for A4 fixed-width printing
```

---

## Build, Run & Save to `D:\` Drive on Windows

### Clone directly into your `D:` drive (Windows Command Prompt / PowerShell)

```bat
D:
git clone https://github.com/mbilalkhan20006/KAREZ-26-600757.git D:\KAREZ_600757
cd D:\KAREZ_600757
```

### Compile and Reproduce All Three Required Runs

```bat
g++ -Wall -Wextra -std=c++17 KAREZ_600757.cpp -o KAREZ_600757.exe
KAREZ_600757.exe < runs\run1.txt > runs\output1.txt
KAREZ_600757.exe < runs\run2.txt > runs\output2.txt
KAREZ_600757.exe < runs\run3.txt > runs\output3.txt
```

---

## Hard-Copy Submission Checklist (Section 11)

1. Print `runs/output1.txt`, `runs/output2.txt`, `runs/output3.txt`, and `printable/KAREZ_600757_numbered.txt` on single-sided A4 paper in Consolas or Courier New (size 8–10).
2. Copy the handwritten sections (`H0`, `W1`–`W6`, `H2`–`H6`) from `written_and_handwritten/` neatly in **your own handwriting** (blue/black pen; diagrams in pencil), adding your name and CMS ID at the top and your signature at the bottom of every handwritten page.
3. Attach your official filled Title Page (Appendix A) and signed Declaration (Appendix B) from the original assignment PDF.
4. Upload **`KAREZ_600757.cpp`** (unchanged — must match the printed code byte-for-byte) to the course LMS.
