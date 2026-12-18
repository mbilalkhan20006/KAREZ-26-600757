# Part 3: Written Answers (W3) and By-Hand Task (H3)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Personal Parameters Used:** $M = 11$, $Q = 12{,}500\text{ L}$  
> **Program Outputs Verified:** Best group = Requests `{3, 6, 9}` ($11{,}300\text{ L}$, priority $26$); Calls: V1 = `4095`, V2 = `409`, V3 = `236`; Small test ($Q_4 = 10{,}600\text{ L}$): Best = `{3, 4}` ($7{,}800\text{ L}$, priority $14$), Calls = `19`.

---

## W3.1 — Why Version 1 Always Makes $2^{M+1} - 1$ Calls

Version 1 unconditionally makes **2 recursive calls** (TAKE and SKIP) at every request from level $0$ to level $M-1$, stopping only at level $M$. This forms a **complete binary tree** of depth $M$:
- Level 0 (root, deciding request 1): $2^0 = 1$ call
- Level 1 (deciding request 2): $2^1 = 2$ calls
- Level 2 (deciding request 3): $2^2 = 4$ calls
- ...
- Level $M$ (all $M$ requests decided, base cases): $2^M$ calls

Total number of calls is the geometric series:

$$\sum_{k=0}^{M} 2^k = 2^{M+1} - 1$$

### Check with My Output ($M = 11$)

$$2^{11+1} - 1 = 2^{12} - 1 = 4096 - 1 = \mathbf{4095}$$

This matches my program's exact output: `Version 1 = 4095`.

---

## W3.2 — Correctness of All Three Versions and Why `<` Cannot Be Changed to `<=`

### Why All Three Versions Give the Same Answer

- **Version 2** only skips a `TAKE` call when `curLitres + s[idx] > Q`. Since all request sizes $s_j > 0$, adding any more requests later can only increase `curLitres`, so no valid subset ($\text{total} \le Q$) can ever exist inside that pruned subtree. Thus, Version 2 visits every feasible leaf in the exact same order as Version 1.
- **Version 3** returns early only when `curPrio + remainingPrio < bestPrio`. Even if we could take **every** remaining request, the final priority would still be **strictly less** than `bestPrio`, so no leaf in that subtree could ever beat the current best group.

### What Goes Wrong If Version 3 Uses `<=` Instead of `<`

If we pruned when `curPrio + remainingPrio <= bestPrio`, Version 3 would throw away subtrees that can **tie `bestPrio` with fewer litres**, violating the tie-breaking rule ("if two groups have the same total priority, the group with fewer litres is better").

### Small Counterexample (2 Requests)

Let $Q = 5000\text{ L}$ and:
- Request 1: $s_1 = 4000\text{ L},\; p_1 = 5$
- Request 2: $s_2 = 2000\text{ L},\; p_2 = 5$

1. Because the search tries **TAKE 1** first, it evaluates `{1}` (since `{1, 2}` exceeds $5000\text{ L}$) and sets `best = {1}` with `bestPrio = 5`, `bestLitres = 4000`.
2. Next, it explores **SKIP 1** (at request 2, `curPrio = 0`, `remainingPrio = p_2 = 5`).
3. Here `curPrio + remainingPrio = 0 + 5 = 5 == bestPrio`.
   - With **`<`** ($5 < 5$ is false): it explores `TAKE 2` and finds `{2}` ($2000\text{ L}$, priority $5$), which **beats** `{1}` because it uses fewer litres ($2000 < 4000$).
   - With **`<=`** ($5 \le 5$ is true): it **prunes immediately** and falsely returns `{1}` ($4000\text{ L}$) instead of `{2}` ($2000\text{ L}$)!

---

## W3.3 — Is Ahmed's Two-Trip Greedy Plan Always Best?

**Answer: NO.** Running the optimal single-trip search once, removing those requests, and running it again is **not** always optimal for two trips.

### Counterexample (4 Requests)

Let tanker capacity be $Q = 1000\text{ L}$ per trip, with 4 requests:

| Request | Size (L) | Priority |
|---:|---:|---:|
| 1 | 400 | 6 |
| 2 | 400 | 6 |
| 3 | 600 | 5 |
| 4 | 600 | 5 |

- **Ahmed's Plan:**
  - **Trip 1 (best single load $\le 1000\text{ L}$):** Takes `{1, 2}` ($400 + 400 = 800\text{ L}$, priority $6 + 6 = \mathbf{12}$), which beats every other feasible combination (`{1, 3}` has priority $11$, `{2, 4}` has priority $11$).
  - **Trip 2 (from remaining `{3, 4}`):** Both remaining requests require $600\text{ L}$, and $600 + 600 = 1200 > 1000$, so Trip 2 can take only `{3}` ($600\text{ L}$, priority **5**).
  - **Ahmed's total priority:** $12 + 5 = \mathbf{17}$.
- **Optimal 2-Trip Plan:**
  - **Trip 1:** `{1, 3}` ($400 + 600 = 1000\text{ L}$, priority **11**).
  - **Trip 2:** `{2, 4}` ($400 + 600 = 1000\text{ L}$, priority **11**).
  - **Optimal total priority:** $11 + 11 = \mathbf{22}$ (all 4 requests served).

Since $22 > 17$, Ahmed's greedy two-trip strategy is **not always best**, because packing both small high-priority requests into Trip 1 wastes 200 L of capacity that could have paired with the larger 600 L requests across two trips.

---

## H3 — Full Recursion Tree of the Small Test (Version 2, Requests 1–4)

### Small Test Data (ID `600757`)

| Request | Size $s_j$ (L) | Priority $p_j$ |
|---:|---:|---:|
| 1 | 8500 | 5 |
| 2 | 4900 | 5 |
| 3 | 2900 | 8 |
| 4 | 4900 | 6 |

$$Q_4 = \frac{8500 + 4900 + 2900 + 4900}{2} = \frac{21200}{2} = \mathbf{10{,}600\text{ L}}$$

- **Total calls:** **19** (matches program output: `calls = 19`)
- **Nodes where best group changes (circle these on your handwritten tree):**
  1. **Call 5** (`{1}`: `L=8500, P=5`)
  2. **Call 9** (`{2, 3}`: `L=7800, P=13`)
  3. **Call 15** (`{3, 4}`: `L=7800, P=14`) ← **Final Best**

### Visual Recursion Tree (Mermaid — Dashed Boxes = Unmade TAKE Calls, Double Circles = Best Group Updated)

```mermaid
flowchart TD
    C1["Call 1: Start<br/>Decide R1 | L=0, P=0"]
    C2["Call 2: TAKE 1<br/>Decide R2 | L=8500, P=5"]
    D2["TAKE 2 not called<br/>13400 > 10600"]
    C3["Call 3: SKIP 2<br/>Decide R3 | L=8500, P=5"]
    D3["TAKE 3 not called<br/>11400 > 10600"]
    C4["Call 4: SKIP 3<br/>Decide R4 | L=8500, P=5"]
    D4["TAKE 4 not called<br/>13400 > 10600"]
    C5((("Call 5: SKIP 4<br/>Leaf {1} | L=8500, P=5<br/>★ NEW BEST")))

    C6["Call 6: SKIP 1<br/>Decide R2 | L=0, P=0"]
    C7["Call 7: TAKE 2<br/>Decide R3 | L=4900, P=5"]
    C8["Call 8: TAKE 3<br/>Decide R4 | L=7800, P=13"]
    D8["TAKE 4 not called<br/>12700 > 10600"]
    C9((("Call 9: SKIP 4<br/>Leaf {2,3} | L=7800, P=13<br/>★ NEW BEST")))
    C10["Call 10: SKIP 3<br/>Decide R4 | L=4900, P=5"]
    C11["Call 11: TAKE 4<br/>Leaf {2,4} | L=9800, P=11"]
    C12["Call 12: SKIP 4<br/>Leaf {2} | L=4900, P=5"]

    C13["Call 13: SKIP 2<br/>Decide R3 | L=0, P=0"]
    C14["Call 14: TAKE 3<br/>Decide R4 | L=2900, P=8"]
    C15((("Call 15: TAKE 4<br/>Leaf {3,4} | L=7800, P=14<br/>★ FINAL BEST")))
    C16["Call 16: SKIP 4<br/>Leaf {3} | L=2900, P=8"]
    C17["Call 17: SKIP 3<br/>Decide R4 | L=0, P=0"]
    C18["Call 18: TAKE 4<br/>Leaf {4} | L=4900, P=6"]
    C19["Call 19: SKIP 4<br/>Leaf {} | L=0, P=0"]

    C1 --> C2
    C1 --> C6
    C2 -.-> D2
    C2 --> C3
    C3 -.-> D3
    C3 --> C4
    C4 -.-> D4
    C4 --> C5

    C6 --> C7
    C6 --> C13
    C7 --> C8
    C7 --> C10
    C8 -.-> D8
    C8 --> C9
    C10 --> C11
    C10 --> C12

    C13 --> C14
    C13 --> C17
    C14 --> C15
    C14 --> C16
    C17 --> C18
    C17 --> C19

    style D2 stroke-dasharray: 5 5,fill:#f9f9f9
    style D3 stroke-dasharray: 5 5,fill:#f9f9f9
    style D4 stroke-dasharray: 5 5,fill:#f9f9f9
    style D8 stroke-dasharray: 5 5,fill:#f9f9f9
    style C5 stroke:#d97706,stroke-width:3px
    style C9 stroke:#d97706,stroke-width:3px
    style C15 stroke:#16a34a,stroke-width:3px
```

### Complete Call-by-Call Trace Table (All 19 Calls)

| Call # | Action | Request Decided | Litres `L` | Priority `P` | Note / Best Update |
|---:|---|---|---:|---:|---|
| 1 | START | Req 1 (8500, P5) | 0 | 0 | Root |
| 2 | TAKE 1 | Req 2 (4900, P5) | 8500 | 5 | TAKE 2 dashed (`13400 > 10600`) |
| 3 | SKIP 2 | Req 3 (2900, P8) | 8500 | 5 | TAKE 3 dashed (`11400 > 10600`) |
| 4 | SKIP 3 | Req 4 (4900, P6) | 8500 | 5 | TAKE 4 dashed (`13400 > 10600`) |
| **5** | SKIP 4 | Leaf `{1}` | 8500 | 5 | **CIRCLE — Best updated to `{1}` (8500 L, P=5)** |
| 6 | SKIP 1 | Req 2 (4900, P5) | 0 | 0 | — |
| 7 | TAKE 2 | Req 3 (2900, P8) | 4900 | 5 | — |
| 8 | TAKE 3 | Req 4 (4900, P6) | 7800 | 13 | TAKE 4 dashed (`12700 > 10600`) |
| **9** | SKIP 4 | Leaf `{2, 3}` | 7800 | 13 | **CIRCLE — Best updated to `{2, 3}` (7800 L, P=13)** |
| 10 | SKIP 3 | Req 4 (4900, P6) | 4900 | 5 | — |
| 11 | TAKE 4 | Leaf `{2, 4}` | 9800 | 11 | `11 < 13` (no change) |
| 12 | SKIP 4 | Leaf `{2}` | 4900 | 5 | `5 < 13` (no change) |
| 13 | SKIP 2 | Req 3 (2900, P8) | 0 | 0 | — |
| 14 | TAKE 3 | Req 4 (4900, P6) | 2900 | 8 | — |
| **15** | TAKE 4 | Leaf `{3, 4}` | 7800 | 14 | **CIRCLE — Final Best `{3, 4}` (7800 L, P=14)** |
| 16 | SKIP 4 | Leaf `{3}` | 2900 | 8 | `8 < 14` (no change) |
| 17 | SKIP 3 | Req 4 (4900, P6) | 0 | 0 | — |
| 18 | TAKE 4 | Leaf `{4}` | 4900 | 6 | `6 < 14` (no change) |
| 19 | SKIP 4 | Leaf `{}` | 0 | 0 | `0 < 14` (no change) |
