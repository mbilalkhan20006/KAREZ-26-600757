# Part 4: Written Answers (W4) and By-Hand Task (H4)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Personal Parameters Used:** $R = 14$, $C = 17$, $\text{SM} = 6$, $\text{DIR} = 5$ (`W S E N`), $\text{KW} = 2$, $\text{KB} = 3$  
> **Map Summary:** Total cells = $14 \times 17 = 238$; Rocks = $3$ at `(4,11)`, `(4,16)`, `(9,16)`; Wells = $2$ at `(11,12)` (Basin D) and `(9,4)` (Basin G); Non-rock cells = $235$; Sinks = $7$ (Basins A–G); Storm at `(2,6)` with $P = 75\text{ mm}$.

---

## W4.1 — Why `findSink` Never Runs Forever, and What Happens with Equal-Height Flow

### Why `findSink` Always Terminates

Every recursive step moves from cell $(r, c)$ to a neighbour $(r', c')$ that is **strictly lower**:

$$h[r'][c'] < h[r][c]$$

Because heights are finite integers and every step strictly decreases the height, a path can **never revisit a cell** (no cycle is possible). Since the grid has at most $R \times C$ cells (238 cells for my map), any path must reach a sink or well in at most $R \times C - 1$ steps.

### What Would Happen If Water Could Flow to an Equal Neighbour

If the rule allowed $h[\text{neighbour}] \le h[\text{cell}]$, two adjacent cells of the same height could point to **each other**, forming an **infinite cycle** (infinite recursion → stack overflow crash).

### Small Example (1×2 Flat Map)

```text
Heights:  [ 50 ]  [ 50 ]
Flow:     [  > ]  [  < ]   <-- infinite loop!
```

Cell `(0, 0)` has height 50 and sees equal neighbour `(0, 1)` (height 50), so `(0, 0)` flows East (`>`). Cell `(0, 1)` sees equal neighbour `(0, 0)` (height 50), so `(0, 1)` flows West (`<`). Calling `findSink(0, 0)` bounces `(0, 0) -> (0, 1) -> (0, 0) -> ...` forever.

---

## W4.2 — Formula for Calls with Memory

**Formula to explain:**
$$\text{calls with memory} = (\text{number of non-rock cells}) + (\text{number of non-rock cells that are not sinks})$$

### Proof

Consider the loop that calls `findSinkMemo(i, j)` once for every non-rock cell $(i, j)$:
1. **Top-level calls from the loop:** There is exactly **1** top-level call for every non-rock cell. That accounts for `+ (number of non-rock cells)`.
2. **Internal recursive calls (from a cell to its downhill neighbour):** Because memoization saves the answer of every cell $(r, c)$ the **first time** its recursive body runs (before returning), each non-rock cell executes its recursive transition **at most once** across the entire run.
   - If $(r, c)$ is a **sink** (or well), it makes **0** recursive calls.
   - If $(r, c)$ is **not a sink**, it makes **exactly 1** recursive call to its downhill neighbour `(nextR[r][c], nextC[r][c])` (even if that neighbour is already cached, the call is still entered and counted before returning immediately).
   - That accounts for `+ (number of non-rock cells that are not sinks)`.

Adding both gives the exact identity!

### Check with My Numbers (ID `600757`)

- Total grid cells: $14 \times 17 = 238$
- Rock cells (`KB`): $3$
- Non-rock cells: $238 - 3 = \mathbf{235}$
- Sinks (number of basins, A–G): $\mathbf{7}$ (5 natural sinks + 2 wells)
- Non-rock cells that are not sinks: $235 - 7 = \mathbf{228}$
- Formula prediction:
  $$235 + 228 = \mathbf{463}$$
- Program output (`runs/output1.txt`): `Calls: with memory = 463` — **exact match!**

*(Also verified on the 5×5 `TESTMAP` in H4: 25 non-rock cells, 1 sink → $25 + 24 = \mathbf{49}$, matching `Calls: with memory = 49`!)*

---

## W4.3 — Why Smoothing Must Use a Second Array

In one smoothing round, every cell's new height must be the average of the **old** heights of itself and its neighbours. If we overwrite `h[i][j]` **in place** while scanning left-to-right, then when computing `h[i][j+1]`, its western neighbour `h[i][j]` already holds the **new** smoothed value instead of the **old** value — contaminating the average and making the result depend on scan order.

### 1×4 Example Showing the Difference

Initial 1×4 map: `[ 0, 0, 0, 100 ]`

1. **Correct smoothing (using a second array `tmp`):**
   - `tmp[0] = (0 + 0) / 2 = 0`
   - `tmp[1] = (0 + 0 + 0) / 3 = 0`
   - `tmp[2] = (0 + 0 + 100) / 3 = 33`
   - `tmp[3] = (0 + 100) / 2 = 50`
   - Result: **`[ 0, 0, 33, 50 ]`**

2. **Wrong "in-place" smoothing (left-to-right):**
   - `h[0] = (0 + 0) / 2 = 0`
   - `h[1] = (0 + 0 + 0) / 3 = 0`
   - `h[2] = (0 + 0 + 100) / 3 = 33` (overwrites `h[2]` from `0` to `33`!)
   - `h[3] = (33 + 100) / 2 = 66` (uses new `h[2] = 33` instead of old `0`!)
   - Result: **`[ 0, 0, 33, 66 ]`** ≠ `[ 0, 0, 33, 50 ]`!

---

## W4.4 — Water Per Cell by Basin & Optimal New Well Location

### Water Collected Per Cell (ID `600757`)

| Basin | Sink `(r, c)` | Kind | Cells | Total Water (L) | Water per Cell (L/cell) |
|:---:|:---:|:---|---:|---:|---:|
| **A** | `(0, 10)` | NATURAL | 118 | 879,000 | **7,449** *(highest)* |
| **G** | `(9, 4)` | WELL | 3 | 15,000 | 5,000 |
| **B** | `(7, 10)` | NATURAL | 35 | 123,000 | 3,514 |
| **F** | `(10, 3)` | NATURAL | 14 | 27,000 | 1,928 |
| **E** | `(12, 4)` | NATURAL | 27 | 35,400 | 1,311 |
| **C** | `(8, 11)` | NATURAL | 35 | 3,000 | 85 |
| **D** | `(11, 12)` | WELL | 3 | 0 | 0 |

**Basin A** collects the most water per cell at **7,449 L/cell** (879,000 L across 118 cells), because the storm is centered at `(2, 6)` ($P = 75\text{ mm}$) right in the heart of Basin A.

### Where I Would Dig One New Well (Using My Maps)

I would dig the new well at cell **`(1, 9)`** (or **`(1, 10)`**) inside Basin A, right along the main east-flowing drainage channel in Row 1 (`> > > > > > > > > > ^`).
- **Why here (based on the flow and rain maps):** Almost every high-rainfall cell around the storm center `(2, 6)` (columns 0–9, rows 0–6, receiving 45–75 mm of rain) funnels straight into Row 1 and flows eastward through `(1, 6) → (1, 7) → (1, 8) → (1, 9)` before turning north to the map boundary sink `(0, 10)`. Placing a well at `(1, 9)` turns that bottleneck into a controlled storage well that captures the storm's peak runoff cleanly before it reaches the northern edge of the valley.
- **Why NOT in dry Basin C:** Looking at the rain map, Basin C (bottom-right, rows 7–13, cols 11–16) lies far from the storm and gets almost zero rain (`3,000 L` total across 35 cells — and 0 mm in rows 10–13). Digging a well where no rain falls would yield an empty well just like existing Well D at `(11, 12)` (`0 L`). Instead, water should be captured at `(1, 9)` where rain is abundant and moved via pipes to Basin C (as discussed in W6.3).

---

## H4 — Water Flow on the Top-Left 5×5 Corner of My Height Map

### Top-Left 5×5 Sub-Map (Rows 0–4, Cols 0–4, No Wells/Rocks, `DIR = 5: W S E N`)

```text
      c0   c1   c2   c3   c4
r0:  366  356  354  350  336
r1:  355  348  343  339  330
r2:  375  362  358  354  347
r3:  388  381  371  372  371
r4:  406  393  392  392  394
```

### Complete 25-Row Trace Table (Direction Order: `W, S, E, N`)

| # | Cell `(r,c)` | Height | Neighbours (`W, S, E, N`) | Lowest Strictly Lower Neighbour | Arrow |
|---:|:---:|---:|---|---|:-:|
| 1 | `(0,0)` | 366 | `W:-, S:355, E:356, N:-` | `S (1,0) = 355` | `v` |
| 2 | `(0,1)` | 356 | `W:366, S:348, E:354, N:-` | `S (1,1) = 348` | `v` |
| 3 | `(0,2)` | 354 | `W:356, S:343, E:350, N:-` | `S (1,2) = 343` | `v` |
| 4 | `(0,3)` | 350 | `W:354, S:339, E:336, N:-` | `E (0,4) = 336` | `>` |
| 5 | `(0,4)` | 336 | `W:350, S:330, E:-, N:-` | `S (1,4) = 330` | `v` |
| 6 | `(1,0)` | 355 | `W:-, S:375, E:348, N:366` | `E (1,1) = 348` | `>` |
| 7 | `(1,1)` | 348 | `W:355, S:362, E:343, N:356` | `E (1,2) = 343` | `>` |
| 8 | `(1,2)` | 343 | `W:348, S:358, E:339, N:354` | `E (1,3) = 339` | `>` |
| 9 | `(1,3)` | 339 | `W:343, S:354, E:330, N:350` | `E (1,4) = 330` | `>` |
| 10 | `(1,4)` | 330 | `W:339, S:347, E:-, N:336` | **None (Sink)** | `o` |
| 11 | `(2,0)` | 375 | `W:-, S:388, E:362, N:355` | `N (1,0) = 355` | `^` |
| 12 | `(2,1)` | 362 | `W:375, S:381, E:358, N:348` | `N (1,1) = 348` | `^` |
| 13 | `(2,2)` | 358 | `W:362, S:371, E:354, N:343` | `N (1,2) = 343` | `^` |
| 14 | `(2,3)` | 354 | `W:358, S:372, E:347, N:339` | `N (1,3) = 339` | `^` |
| 15 | `(2,4)` | 347 | `W:354, S:371, E:-, N:330` | `N (1,4) = 330` | `^` |
| 16 | `(3,0)` | 388 | `W:-, S:406, E:381, N:375` | `N (2,0) = 375` | `^` |
| 17 | `(3,1)` | 381 | `W:388, S:393, E:371, N:362` | `N (2,1) = 362` | `^` |
| 18 | `(3,2)` | 371 | `W:381, S:392, E:372, N:358` | `N (2,2) = 358` | `^` |
| 19 | `(3,3)` | 372 | `W:371, S:392, E:371, N:354` | `N (2,3) = 354` | `^` |
| 20 | `(3,4)` | 371 | `W:372, S:394, E:-, N:347` | `N (2,4) = 347` | `^` |
| 21 | `(4,0)` | 406 | `W:-, S:-, E:393, N:388` | `N (3,0) = 388` | `^` |
| 22 | `(4,1)` | 393 | `W:406, S:-, E:392, N:381` | `N (3,1) = 381` | `^` |
| 23 | `(4,2)` | 392 | `W:393, S:-, E:392, N:371` | `N (3,2) = 371` | `^` |
| 24 | `(4,3)` | 392 | `W:392, S:-, E:394, N:372` | `N (3,3) = 372` | `^` |
| 25 | `(4,4)` | 394 | `W:392, S:-, E:-, N:371` | `N (3,4) = 371` | `^` |

### Resulting Flow Map and Basin Map (Verified with `TESTMAP 5 5` in `runs/output3.txt`)

```text
Flow Map (5x5):          Basin Map (5x5):
v v v > v                A A A A A
> > > > o                A A A A A
^ ^ ^ ^ ^                A A A A A
^ ^ ^ ^ ^                A A A A A
^ ^ ^ ^ ^                A A A A A
```

- **Basin A:** Sink at `(1, 4)`, height `330`, NATURAL, **25 cells**.
- **Calls:** with memory = `49`, without memory = `110`. (Exact match with `TESTMAP 5 5` in `runs/output3.txt`!)
