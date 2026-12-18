# Part 2: Written Answers (W2) and By-Hand Tasks (H2)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Personal Parameters Used:** $N = 15$, $\text{PCT} = 48$, $\text{VAR} = 1$, $D = 2{,}216{,}465\text{ L}$, $V = 1{,}063{,}903\text{ L}$

---

## W2.1 — Overflow in Policy B (`V * d`)

**Question:** Take your mohalla with the largest demand. Compute $V \times d$ for it. Show that this number does not fit in an `int`. What would Policy B print if you used `int`?

### Working

- Largest-demand mohalla for ID `600757`: **Mohalla 5 (`OJ-492`, Residential, 4100 residents)** with $d_5 = 307{,}500\text{ L}$.
- Available water: $V = 1{,}063{,}903\text{ L}$.
- Exact product:
  $$V \times d_5 = 1{,}063{,}903 \times 307{,}500 = \mathbf{327{,}150{,}172{,}500}$$
- Largest 32-bit signed `int`: $2^{31} - 1 = \mathbf{2{,}147{,}483{,}647}$.
- Clearly $327{,}150{,}172{,}500 > 2{,}147{,}483{,}647$ (it is over **152 times larger** than `INT_MAX`, requiring 39 bits).

### What Policy B Would Print with 32-Bit `int`

Using 32-bit signed `int` (`g++` two's-complement wrap-around):
- `V * d5` wraps modulo $2^{32}$ to **`732,658,004`** instead of `327,150,172,500`.
- Dividing by $D = 2{,}216{,}465$ gives:
  $$\text{base}_5 = \frac{732{,}658{,}004}{2{,}216{,}465} = \mathbf{330\text{ litres}}$$
  (instead of the true allocation of **`147,600` litres**!).
- Furthermore, other mohallas would also overflow (some even wrapping to **negative** numbers), causing `sum(base)` to be completely wrong, `left = V - sum(base)` to be huge instead of $< N$, and the Policy B output and P2 signature to fail completely.

---

## W2.2 — Comparing Policies A and B Using the Four Measures

| Measure | Policy A (Priority, `VAR=1`) | Policy B (Largest Remainder) |
|---|---:|---:|
| **FULL** ($a_i = d_i$) | **7** | **0** |
| **ZERO** ($a_i = 0$) | **7** | **0** |
| **MIN%** | **0%** | **47%** |
| **AVG%** | **46%** | **47%** |

### Who Wins and Who Loses?

- **In Policy A (serving order: `13, 15, 4, 5, 2, 3, 7, 12, 11, 6, 14, 10, 9, 8, 1`):**
  - **Winners (get 100% full demand):** All three Schools — Mohallas **13 (`BT-126`)**, **15 (`JJ-315`)**, and **4 (`NW-415`)** — plus the four largest Residential mohallas (since `VAR = 1` puts larger demand first) — Mohallas **5 (`OJ-492`)**, **2 (`PT-825`)**, **3 (`OL-374`)**, and **7 (`JT-403`)**.
  - **Partial loser:** Mohalla **12 (`QQ-160`, Residential)** gets only the leftover `6,563 L` out of `201,900 L` (3%).
  - **Complete losers (get 0 litres):** Four Residential mohallas — **11 (`VC-616`)**, **6 (`WV-684`)**, **14 (`LE-984`)**, **10 (`CX-594`)** — and all three Farms — **9 (`KN-984`)**, **8 (`WO-261`)**, **1 (`VQ-405`)**.
- **In Policy B (Proportional / Largest Remainder):**
  - **Winners (compared to Policy A):** The seven zero-water mohallas (**11, 6, 14, 10, 9, 8, 1**) and Mohalla **12**, which all rise from 0%–3% up to **47%–48%** (`MIN% = 47%`, `ZERO = 0`).
  - **Losers (compared to Policy A):** The three Schools (**13, 15, 4**) and four largest Residential mohallas (**5, 2, 3, 7**), which drop from 100% down to **47%–48%** (`FULL = 0`).

---

## W2.3 — My Custom Policy C (Explanation, Pseudocode, and Measures)

### Explanation (~150 words)

My Policy C is **Essential Services First, Fair Proportional Share for the Rest**. In a water crisis, cutting off schools or hospitals threatens children's and patients' health, yet cutting off seven entire residential and farming neighbourhoods to zero litres (as Policy A does) is also unacceptable. Therefore, Policy C uses two stages. First, it guarantees **100% of daily demand** to all essential public services — every **Hospital (`H`)** and **School (`S`)** — provided total essential demand does not exceed available water $V$ (otherwise, $V$ is shared proportionally among `H` and `S`). Second, all remaining water ($V_{\text{rem}} = V - D_{\text{H+S}}$) is shared proportionally using the **Largest Remainder Method (Policy B)** among all **Residential (`R`)** and **Farm (`F`)** mohallas. This guarantees every mohalla stays within $[0, d_i]$ and the total distributed equals $V$ exactly.

### Pseudocode

```text
POLICY_C(N, V, type[], d[]):
    separate indices into essential (type H or S) and other (type R or F)
    D_ess = sum of d[i] for i in essential
    if essential is non-empty and D_ess >= V:
        allocate V among essential using LargestRemainder (Policy B)
        allocate 0 to all other mohallas
        return
    for each i in essential:
        a[i] = d[i]
    V_rem = V - D_ess
    if other is non-empty and V_rem > 0:
        allocate V_rem among other using LargestRemainder (Policy B)
```

### Policy C Measures vs. A and B (ID `600757`)

| Measure | Policy A | Policy B | **Policy C** |
|---|---:|---:|---:|
| **FULL** | 7 | 0 | **3** (Schools 4, 13, 15) |
| **ZERO** | 7 | 0 | **0** |
| **MIN%** | 0% | 47% | **46%** |
| **AVG%** | 46% | 47% | **56%** |

- **Better than Policy A on:** `ZERO` (0 vs. 7 — nobody is left dry), `MIN%` (46% vs. 0%), and `AVG%` (56% vs. 46%).
- **Better than Policy B on:** `FULL` (3 vs. 0 — all 3 schools get 100% of their water) and `AVG%` (56% vs. 47%).
- **Worse than Policy A on:** `FULL` (3 vs. 7, because four large residential mohallas no longer take 100% at the expense of others).
- **Worse than Policy B on:** `MIN%` (46% vs. 47% — residential and farm mohallas give up about 1.5 percentage points so schools can stay at 100%).

---

## W2.4 — Feel: Living in the Mohalla with the Smallest Percentage Under Policy C

*(6–8 lines reflection)*

Under my Policy C, the smallest percentage is **46%** (shared across all Residential and Farm mohallas, including my hypothetical family's residential neighbourhood such as `OJ-492` or `PT-825`). Getting less than half of our daily water would still be hard — my family would have to ration bathing, laundry, and cleaning carefully every day. However, compared to Policy A where half of the valley receives literally zero litres, receiving 46% means our household still has safe drinking and cooking water every day. Knowing that the tiny 1% drop from Policy B's 47% to 46% keeps all three schools (`NW-415`, `BT-126`, `JJ-315`) at 100% makes that sacrifice feel genuinely fair to me, because children from our own neighbourhood attend those schools. I still consider Policy C fair overall, though if I were to improve it further, I would also give Residential homes a slightly higher weight than Farms during extreme droughts so drinking water for families always comes before irrigation.

---

## W2.5 — Binary Search vs. Linear Search for 1,000,000 Mohallas

For $N = 1{,}000{,}000$ sorted mohallas:

- **Binary search (worst case):** About **20 comparisons**. Each comparison cuts the search range $[lo, hi)$ in half, so the worst-case number of comparisons is $\lceil \log_2(1{,}000{,}000) \rceil = 20$ (since $2^{19} = 524{,}288 < 1{,}000{,}000 < 1{,}048{,}576 = 2^{20}$).
- **Linear search (worst case):** **1,000,000 comparisons**. When $X$ is greater than or equal to every demand in the sorted array, the loop `while (pos < N)` checks every single element from index `0` to `999,999` before terminating.
- **Why:** Binary search uses the sorted order to eliminate half the remaining elements on every step ($O(\log_2 N)$), whereas linear search inspects elements one by one ($O(N)$), making binary search roughly **50,000 times faster** for one million mohallas.

---

## H2(a) — Flowchart of Policy A (Draw by Hand with Standard Symbols)

> **Standard Symbols Key for Hand Drawing:**  
> Oval = Start / End | Parallelogram = Input / Output | Rectangle = Process | Diamond = Decision

```mermaid
flowchart TD
    S(["Start Policy A"]) --> IN[/"Input N, V, VAR, mType[0..N-1], d[0..N-1]"/]
    IN --> INIT["Initialize order[i] = i for i = 0..N-1"]
    INIT --> SORT["Sort order[] by type (H,S,R,F),<br/>then demand (asc if VAR=0, desc if VAR=1),<br/>tie-break smaller mohalla number"]
    SORT --> SET["rem = V, i = 0"]
    SET --> LOOP{"i < N ?"}
    LOOP -- "No" --> OUT[/"Output order[] and allocA[0..N-1]"/]
    OUT --> END(["End"])
    LOOP -- "Yes" --> IDX["idx = order[i]"]
    IDX --> CHK{"rem >= d[idx] ?"}
    CHK -- "Yes" --> FULL["allocA[idx] = d[idx]<br/>rem = rem - d[idx]"]
    CHK -- "No" --> PART["allocA[idx] = rem<br/>rem = 0"]
    FULL --> INC["i = i + 1"]
    PART --> INC
    INC --> LOOP
```

### Printable ASCII Reference for H2(a)

```text
         ( Start Policy A )
                 |
                 v
    / Input N, V, VAR, type[], d[] /
                 |
                 v
    [ Set order[i] = i for i=0..N-1 ]
                 |
                 v
    [ Sort order[] by Type (H,S,R,F),  ]
    [ Demand (VAR=0 asc / VAR=1 desc), ]
    [ then smaller mohalla index       ]
                 |
                 v
         [ rem = V,  i = 0 ]
                 |
        +------->+
        |        v
        |    < i < N ? > --No--> / Output order[], allocA[] / --> ( End )
        |        | Yes
        |        v
        |  [ idx = order[i] ]
        |        |
        |        v
        |  < rem >= d[idx] ? >
        |    /           \
        |  Yes            No
        |  v              v
        | [allocA[idx]=d[idx]]  [allocA[idx]=rem]
        | [rem = rem - d[idx]]  [rem = 0        ]
        |    \           /
        |     v         v
        |    [ i = i + 1 ]
        +--------+
```

---

## H2(b) — Hand Trace Table of Policy B on First 4 Mohallas

### Given First 4 Mohallas (ID `600757`, $\text{PCT} = 48$)

- $d_1 = 48{,}000$ (`VQ-405`, F)
- $d_2 = 265{,}650$ (`PT-825`, R)
- $d_3 = 216{,}075$ (`OL-374`, R)
- $d_4 = 16{,}320$ (`NW-415`, S)

### Step 1: Total Demand $D_4$ and Available Water $V_4$

$$D_4 = 48{,}000 + 265{,}650 + 216{,}075 + 16{,}320 = \mathbf{546{,}045\text{ L}}$$

$$V_4 = \left\lfloor \frac{546{,}045 \times 48}{100} \right\rfloor = \left\lfloor \frac{26{,}210{,}160}{100} \right\rfloor = \mathbf{262{,}101\text{ L}}$$

### Step 2: Trace Table (`base`, `rem`, `left`, Extra Litres)

| Mohalla $i$ | Demand $d_i$ | $V_4 \times d_i$ | $\text{base}_i = (V_4 \cdot d_i) / D_4$ | $\text{rem}_i = (V_4 \cdot d_i) \bmod D_4$ | Remainder Rank | Extra Litre? | Final Allocation $a_i$ |
|---:|---:|---:|---:|---:|---:|:---:|---:|
| **1** | 48,000 | 12,580,848,000 | 23,039 | **517,245** | 1st (largest) | **+1** | **23,040** |
| **2** | 265,650 | 69,627,130,650 | 127,511 | **386,655** | 3rd | **+1** | **127,512** |
| **3** | 216,075 | 56,633,473,575 | 103,715 | **416,400** | 2nd | **+1** | **103,716** |
| **4** | 16,320 | 4,277,488,320 | 7,833 | 317,835 | 4th (smallest) | +0 | **7,833** |
| **Total** | **546,045** | — | **262,098** | — | — | **+3** | **262,101** |

### Step 3: Leftover Water & Final Check

- $\text{sum}(\text{base}) = 23{,}039 + 127{,}511 + 103{,}715 + 7{,}833 = 262{,}098$
- $\text{left} = V_4 - 262{,}098 = 262{,}101 - 262{,}098 = \mathbf{3}$ (which is $< 4$).
- Top 3 remainders are: **Mohalla 1** (`517,245`), **Mohalla 3** (`416,400`), and **Mohalla 2** (`386,655`). They each receive **+1 extra litre**. Mohalla 4 (`317,835`) gets no extra litre.
- Verification sum: $23{,}040 + 127{,}512 + 103{,}716 + 7{,}833 = \mathbf{262{,}101} = V_4$.
