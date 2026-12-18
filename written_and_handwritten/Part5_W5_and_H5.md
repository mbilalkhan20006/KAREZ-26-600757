# Part 5: Written Answers (W5) and By-Hand Task (H5)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Personal Parameters Used:** $\text{NR} = 7$ (Reservoirs `A`–`G`), $K = 23$  
> **Generated Pipes (8):** `AB AG BC BD CF DE DG EF`  
> **Program Outputs Verified:** Multiplications: Method 1 = `22`, Method 2 = `7`; Pipe plans = `19` by both methods (`det calls = 1237`, `groups checked = 28`).

---

## W5.1 — Why $A^2[i][i]$ Always Equals the Number of Pipes at Reservoir $i$

By the definition of matrix multiplication:

$$A^2[i][i] = \sum_{j=0}^{\text{NR}-1} A[i][j] \cdot A[j][i]$$

Because our pipe network is **undirected**, $A$ is symmetric ($A[j][i] = A[i][j]$), and every entry $A[i][j]$ is either `0` or `1`:
- If a pipe joins reservoir $i$ and reservoir $j$, then $A[i][j] = A[j][i] = 1$, contributing $1 \times 1 = 1$ to the sum (a 2-step walk $i \to j \to i$).
- If there is no pipe between $i$ and $j$, then $A[i][j] = A[j][i] = 0$, contributing $0 \times 0 = 0$.

Therefore, $A^2[i][i] = \sum_{j=0}^{\text{NR}-1} A[i][j]$, which is **exactly the number of pipes (degree) connected to reservoir $i$**.

---

## W5.2 — Formula for `det` Calls and Feasibility for 20 Reservoirs

### Recurrence and Closed-Form Formula

When `det(m, s)` expands along row 0 for **every** column $0 \dots s-1$ (even when `m[0][col] == 0`), it makes $1$ call for itself plus $s$ recursive calls of size $s-1$:

$$C(1) = 1, \qquad C(s) = 1 + s \cdot C(s - 1) \quad (s \ge 2)$$

Expanding this gives the sum:

$$C(s) = \sum_{k=1}^{s} \frac{s!}{k!} \approx (e - 1) \cdot s! \approx 1.71828 \cdot s!$$

### Verification Table & Check with My Output ($\text{NR} = 7 \implies s = 6$)

| Matrix size $s$ | Formula $1 + s \cdot C(s-1)$ | Calls $C(s)$ |
|---:|---|---:|
| 1 | $1$ | **1** |
| 2 | $1 + 2(1)$ | **3** |
| 3 | $1 + 3(3)$ | **10** |
| 4 | $1 + 4(10)$ | **41** |
| 5 | $1 + 5(41)$ | **206** |
| **6** | $1 + 6(206)$ | **1,237** ← matches my output (`det calls = 1237`)! |

### Estimate for 20 Reservoirs ($s = 19$)

$$C(19) = \mathbf{209{,}020{,}565{,}553{,}572{,}000} \approx \mathbf{2.09 \times 10^{17}\text{ calls}}$$

**Is this method good for 20 reservoirs? NO!** Even at $10^9$ calls per second, $2.09 \times 10^{17}$ calls would take **over 6.6 years** to finish. For larger networks, Gaussian elimination computes the same determinant in $O(s^3)$ time (only a few thousand operations for $s = 19$).

---

## W5.3 — Number of Digits in the True Number of Walks for $K = 23$

- Upper bound using the hint: At each of the $K = 23$ steps, a walk can leave a reservoir through at most $\text{NR} - 1 = 7 - 1 = 6$ pipes:
  $$(\text{NR} - 1)^K = 6^{23} = 789{,}730{,}223{,}053{,}602{,}816 \approx 7.90 \times 10^{17}$$
  That has **up to 18 digits** ($\lfloor 23 \log_{10} 6 \rfloor + 1 = 18$).
- *(Note: For my specific sparse network where degrees are 2 and 3, the actual largest entry of $A^{23}$ without modulo is $139{,}334{,}681$, which has **9 digits**; for denser networks or larger $K$ such as $K = 30, \text{NR} = 8$, $7^{30} \approx 2.25 \times 10^{25}$ has **26 digits**!)*

### Why We Keep Only the Remainder Modulo `1000003`

A 64-bit `long long` holds at most $\approx 9.22 \times 10^{18}$ (19 digits). Without modulo reduction, multiplying two intermediate walk counts (each potentially 10–18 digits) would instantly **overflow `long long`**. Taking `% 1000003` after every multiplication and addition guarantees every entry stays in $[0, 1000002]$, so each product is at most $1000002^2 \approx 10^{12}$, which fits comfortably inside `long long` while still uniquely verifying the exact matrix arithmetic.

---

## W5.4 — Method 2 for 20 Reservoirs and 60 Pipes (Comparison with W5.2)

For $\text{NR} = 20$ reservoirs and $m = 60$ pipes, Method 2 tests every subset of $\text{NR} - 1 = 19$ pipes chosen from $60$:

$$\binom{60}{19} = \frac{60!}{19!\,41!} = \mathbf{2{,}044{,}802{,}197{,}953{,}900} \approx \mathbf{2.04 \times 10^{15}\text{ groups}}$$

- **Is Method 2 good for big networks? NO!** Checking $2.04 \times 10^{15}$ combinations (plus running DFS on each) would still take **weeks to years** on a normal computer.
- **Comparison with W5.2:** Although $2.04 \times 10^{15}$ is about 100 times smaller than naive cofactor `det`'s $2.09 \times 10^{17}$ calls for 20 reservoirs and 60 pipes, **both** naive exponential/factorial methods are completely impractical for large networks. In real engineering, Kirchhoff's Matrix-Tree Theorem solved via **Gaussian elimination** ($O(\text{NR}^3)$) computes the exact answer in microseconds.

---

## H5(a) — Subnetwork `{A, B, C, D}` Pipe Plans and 3×3 Determinant by Hand

### 1. Pipes Between `{A, B, C, D}` in My Network

From my full pipe list (`AB AG BC BD CF DE DG EF`), the pipes with both endpoints in `{A, B, C, D}` are:
- **`AB`**, **`BC`**, **`BD`** (3 pipes total).

### 2. Drawing Every Pipe Plan by Hand

We need $\text{NR} - 1 = 4 - 1 = 3$ pipes connecting all 4 reservoirs `{A, B, C, D}`. Since there are only 3 pipes available and they already form a connected star graph centered at `B` (no cycles, all 4 vertices reachable), there is **exactly 1 pipe plan**:

```text
    A
    |
    B --- C
    |
    D
```

```mermaid
graph TD
    A((A)) --- B((B))
    B --- C((C))
    B --- D((D))
```

**Pipe plan count by drawing:** **1**

### 3. Laplacian Matrix $L$ and 3×3 Minor (Removing Row D and Column D)

Degrees inside `{A, B, C, D}`: $\deg(A) = 1$, $\deg(B) = 3$, $\deg(C) = 1$, $\deg(D) = 1$.

$$L = \begin{pmatrix}
1 & -1 & 0 & 0 \\
-1 & 3 & -1 & -1 \\
0 & -1 & 1 & 0 \\
0 & -1 & 0 & 1
\end{pmatrix}
\quad \xrightarrow{\text{remove row 4, col 4}} \quad
M = \begin{pmatrix}
1 & -1 & 0 \\
-1 & 3 & -1 \\
0 & -1 & 1
\end{pmatrix}$$

### 4. Determinant of $M$ by Hand (Expanding Along Row 0)

$$\det(M) = +1 \cdot \begin{vmatrix} 3 & -1 \\ -1 & 1 \end{vmatrix}
- (-1) \cdot \begin{vmatrix} -1 & -1 \\ 0 & 1 \end{vmatrix}
+ 0 \cdot \begin{vmatrix} -1 & 3 \\ 0 & -1 \end{vmatrix}$$

- First minor: $3(1) - (-1)(-1) = 3 - 1 = 2$
- Second minor: $(-1)(1) - (-1)(0) = -1 - 0 = -1$
- Third minor: $(-1)(-1) - 3(0) = 1$

$$\det(M) = 1(2) + 1(-1) + 0(1) = 2 - 1 + 0 = \mathbf{1}$$

### 5. Verification with `TESTPIPES 4 3` (`runs/output3.txt`)

```text
TESTPIPES (4 reservoirs, 3 pipes): Kirchhoff = 1 (det calls = 10), Groups = 1 (checked = 1)
```

Both answers match **1**!

*(Note: If a 4-reservoir subnetwork were disconnected, no subset of 3 pipes could connect all 4 vertices so Method 2 gives 0; and in the Laplacian minor, the rows of any connected component not containing the removed vertex $D$ sum to the zero vector, making the matrix linearly dependent so $\det = 0$ as well — also verified via `TESTPIPES 4 2` in `runs/output3.txt`.)*

---

## H5(b) — First Row of $A^2$ by Hand (Full 7×7 Matrix $A$)

### Full Matrix $A$ (ID `600757`, Reservoirs `A..G`)

Row 0 (Reservoir `A`) is: `R_A = [ 0, 1, 0, 0, 0, 0, 1 ]` (pipes `AB` and `AG`).

Columns of $A$ (same as rows since $A$ is symmetric):
- Col `A` (0): `[0, 1, 0, 0, 0, 0, 1]`
- Col `B` (1): `[1, 0, 1, 1, 0, 0, 0]`
- Col `C` (2): `[0, 1, 0, 0, 0, 1, 0]`
- Col `D` (3): `[0, 1, 0, 0, 1, 0, 1]`
- Col `E` (4): `[0, 0, 0, 1, 0, 1, 0]`
- Col `F` (5): `[0, 0, 1, 0, 1, 0, 0]`
- Col `G` (6): `[1, 0, 0, 1, 0, 0, 0]`

### Dot Products for Row 0 of $A^2$

Since $A[0][k] = 1$ only at $k = 1$ (`B`) and $k = 6$ (`G`), $A^2[0][j] = A[1][j] + A[6][j]$:

| Entry | Calculation $\sum_k A[0][k] \cdot A[k][j]$ | Value |
|---|---|---:|
| $A^2[A][A]$ | $0(0)+1(1)+0(0)+0(0)+0(0)+0(0)+1(1) = 1 + 1$ | **2** |
| $A^2[A][B]$ | $0(1)+1(0)+0(1)+0(1)+0(0)+0(0)+1(0) = 0 + 0$ | **0** |
| $A^2[A][C]$ | $0(0)+1(1)+0(0)+0(0)+0(0)+0(1)+1(0) = 1 + 0$ | **1** |
| $A^2[A][D]$ | $0(0)+1(1)+0(0)+0(0)+0(1)+0(0)+1(1) = 1 + 1$ | **2** |
| $A^2[A][E]$ | $0(0)+1(0)+0(0)+0(1)+0(0)+0(1)+1(0) = 0 + 0$ | **0** |
| $A^2[A][F]$ | $0(0)+1(0)+0(1)+0(0)+0(1)+0(0)+1(0) = 0 + 0$ | **0** |
| $A^2[A][G]$ | $0(1)+1(0)+0(0)+0(1)+0(0)+0(0)+1(0) = 0 + 0$ | **0** |

**First row of $A^2$:** **`[ 2, 0, 1, 2, 0, 0, 0 ]`**  
Check against program's diagonal of $A^2$: `A: A^2 = 2, pipes = 2` — **exact match!** (The two 2-step walks from A to D are `A -> B -> D` and `A -> G -> D`; the one 2-step walk from A to C is `A -> B -> C`.)
