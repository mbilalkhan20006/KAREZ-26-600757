# KAREZ-26 Test Log (Section 10)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Source File:** `KAREZ_600757.cpp`  
> **Compiler:** `g++ -Wall -Wextra -Werror -std=c++17 KAREZ_600757.cpp -o KAREZ_600757` (0 errors, 0 warnings)

---

## Summary Table (15 Test Cases — Minimum Required: 12)

| Test # | What Was Tested | Input Command(s) | Expected Output (Worked Out Before Running) | Actual Output (`runs/output1..3.txt`) | Status |
|---:|---|---|---|---|:---:|
| **1** | Error: command issued before setting ID | `PARAMS` (before any `ID`) | `ERROR: give ID first` | `ERROR: give ID first` | **PASS** |
| **2** | Error: unrecognized command keyword | `FOOBAR` | `ERROR: unknown command` | `ERROR: unknown command` | **PASS** |
| **3** | Error: missing required parameter | `ID` (and `FIND`, `TESTMAP 5`) | `ERROR: missing value` | `ERROR: missing value` | **PASS** |
| **4** | Error: non-digit / invalid number argument | `ID 12a3` (and `TESTPIPES 4 abc`) | `ERROR: bad number` | `ERROR: bad number` | **PASS** |
| **5** | Error: ID exceeds valid range `0..999999` | `ID 1000000` | `ERROR: ID must be from 0 to 999999` | `ERROR: ID must be from 0 to 999999` | **PASS** |
| **6** | Demo ID `314159` full signature check | `ID 314159`, `SIGN`, `QUIT` | `P0=663833860`, `P1=376914424`, `P2=732136310`, `P3=243227951`, `P4=557694474`, `P5=829561596`, `P6=932998850`, `FINAL=931638508` | Exact match on all 8 signatures (`runs/output2.txt`) | **PASS** |
| **7** | Personal CMS ID `600757` parameters (H0 cross-check) | `ID 600757` | `N=15, PCT=48, VAR=1, M=11, Q=12500, R=14, C=17, SM=6, DIR=5, KW=2, KB=3, NR=7, K=23`, `P0=70810419` | Exact match on all 13 values and `P0 SIGNATURE = 70810419` | **PASS** |
| **8** | `TESTMAP 1 1` single-cell map boundary case | `TESTMAP 1 1` / `100` | Flow `o`, Basin `A`, sink `(0,0)` height `100`, 1 cell, calls: memo `1`, no-memo `1` | Flow `o`, Basin `A`, sink `(0,0)`, calls: `1` / `1` | **PASS** |
| **9** | `TESTMAP 3 3` flat map (all heights equal = `50`) | `TESTMAP 3 3` / three rows of `50 50 50` | All 9 cells are sinks (`o`) → 9 basins `A..I` (1 cell each); calls: memo `9`, no-memo `9` *(see explanation below)* | 9 sinks `A..I`, 1 cell each, calls: `9` / `9` | **PASS** |
| **10** | `TESTMAP 5 5` H4 hand-trace verification (`DIR=5`) | `TESTMAP 5 5` with top-left 5×5 of ID `600757` height map | Single basin `A` at sink `(1,4)` height `330`, 25 cells, calls with memory = $25+24=49$ | Basin `A` at `(1,4)` height `330`, 25 cells, calls: `49` memo / `110` no-memo | **PASS** |
| **11** | `TESTPIPES 4 3` H5 subnetwork `{A,B,C,D}` | `TESTPIPES 4 3` with `AB, BC, BD` | Star tree on 4 nodes → Kirchhoff = `1` (`det calls = 10`), Groups = `1` (`checked = 1`) | `Kirchhoff = 1 (det calls = 10), Groups = 1 (checked = 1)` | **PASS** |
| **12** | `TESTPIPES 4 6` complete graph $K_4$ (Cayley's formula $4^{4-2}=16$) | `TESTPIPES 4 6` with all 6 edges | Kirchhoff = `16` (`det calls = 10`), Groups = `16` (`checked = C(6,3) = 20`) | `Kirchhoff = 16 (det calls = 10), Groups = 16 (checked = 20)` | **PASS** |
| **13** | `TESTPIPES 5 10` complete graph $K_5$ (Cayley's formula $5^{5-2}=125$) | `TESTPIPES 5 10` with all 10 edges | Kirchhoff = `125` (`det calls = 41`), Groups = `125` (`checked = C(10,4) = 210`) | `Kirchhoff = 125 (det calls = 41), Groups = 125 (checked = 210)` | **PASS** |
| **14** | `TESTPIPES 4 2` disconnected network | `TESTPIPES 4 2` with `AB, CD` | Disconnected → Kirchhoff = `0`, Groups = `0` (`checked = 0` since $< 3$ pipes) | `Kirchhoff = 0 (det calls = 10), Groups = 0 (checked = 0)` | **PASS** |
| **15** | `FIND` case-insensitive search (hit and miss) + SMS round-trip | `FIND vq-405`, `FIND zz-999`, `REPORT` | `vq-405` finds Mohalla 1 (`VQ-405`), `zz-999` prints `NOT FOUND`, `ROUND TRIP: OK` | Mohalla 1 found in 4 comps; `NOT FOUND: ZZ-999` (4 comps); `ROUND TRIP: OK` | **PASS** |

---

## Explanation for Test 9 (Map Where All Heights Are Equal)

When all cells in a $3 \times 3$ map have the exact same height (`50`), **no cell has a strictly lower neighbour** ($50 < 50$ is false). Under the Part 4 flow rules, water only flows to a neighbour whose height is **strictly less** than the current cell's height. Consequently:
1. Every single cell becomes a **natural sink** (`o`).
2. Every cell forms its **own 1-cell basin**, named `A` through `I` in row-major order (since all sink heights are equal at `50`, tie-breaking sorts by smaller row first, then smaller column).
3. Neither `findSinkMemo` nor `findSinkNoMemo` ever makes a deeper recursive call, so both make exactly **9 calls** (matching $9 + 0 = 9$ by the W4.2 formula).
