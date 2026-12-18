# Part 1: Written Answers (W1)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Note for Hard-Copy Submission (Section 11.2):** Place the printed Part 1 output from `runs/output1.txt` immediately before these written answers, copy the answers in your own handwriting, and sign the bottom of each handwritten page.

---

## W1.1 — Integer Overflow in the Random Number Generator

**Question:** Compute $(\text{ID} \times 10 + 1) \times 48271$ for your ID with a calculator. Is it bigger than $2147483647$, the largest `int`? Change your `state` to `int`, run the program, and write down the first three numbers you get. Explain what went wrong.

### Calculation

For $\text{ID} = 600757$:

1. Initial Part 1 state:
   $$\text{state}_0 = 600757 \times 10 + 1 = 6007571$$
2. Multiply by $48271$:
   $$6007571 \times 48271 = 289{,}991{,}459{,}741$$
3. Compare with the largest 32-bit signed `int` ($2^{31} - 1 = 2{,}147{,}483{,}647$):
   $$289{,}991{,}459{,}741 > 2{,}147{,}483{,}647$$
   Yes, it is **about 135 times larger** than the maximum value a 32-bit signed `int` can store.

### Experiment with `int state` (Compiled with `g++`)

When `state` is changed from `long long` to 32-bit signed `int`, the first three calls to `nextRandom(state)` produce:

1. Call 1: **`-2066316387`**
2. Call 2: **`-1132801869`**
3. Call 3: **`2044594173`**

### Explanation of What Went Wrong

A standard 32-bit signed `int` can only hold values from $-2{,}147{,}483{,}648$ to $+2{,}147{,}483{,}647$. Because $6007571 \times 48271 = 289{,}991{,}459{,}741$ exceeds $2{,}147{,}483{,}647$, the multiplication **overflows** before `% 2147483647` is even applied. In two's-complement 32-bit arithmetic, the upper bits are truncated, wrapping the result around into a negative or completely corrupted value (the first product wraps to $-2{,}066{,}316{,}387$, and in C++ `%` on a negative number stays negative). This breaks every subsequent random draw, can produce negative array indices or negative sizes/locations, and makes the P1 signature completely wrong. Using 64-bit `long long` (max $\approx 9.22 \times 10^{18}$) easily holds $(2147483646 \times 48271 \approx 1.04 \times 10^{14})$ without overflowing.

---

## W1.2 — Number of Possible Mohalla Codes and the "Draw Again" Rule

**Question:** How many different codes are possible? Use this number to explain why two equal codes are rare. Why does the program still need the "draw again" rule?

### Calculation

Each mohalla code has the format `L1 L2 - d1 d2 d3`, where:
- `L1` is an uppercase letter from `'A'` to `'Z'` → **26** choices.
- `L2` is an uppercase letter from `'A'` to `'Z'` → **26** choices.
- `num` is a 3-digit integer from `100` to `999` → $999 - 100 + 1 = \mathbf{900}$ choices.

Total number of distinct possible codes:

$$26 \times 26 \times 900 = 676 \times 900 = \mathbf{608{,}400}$$

### Why Two Equal Codes Are Rare

For my ID (`600757`), there are only $N = 15$ mohallas (and across all IDs, at most $N = 18$). The number of unordered pairs among 15 mohallas is $\binom{15}{2} = \frac{15 \times 14}{2} = 105$. Because each pair has only a $\frac{1}{608{,}400}$ chance of colliding, the probability that any two of the 15 mohallas get the same code is roughly:

$$\frac{105}{608{,}400} \approx 0.000173 \quad (\text{about } 0.017\%, \text{ or less than 1 in 5,700}).$$

### Why the Program Still Needs the "Draw Again" Rule

1. **Rare does not mean impossible:** With hundreds of students (or millions of possible 6-digit CMS IDs from `000000` to `999999`), around 170+ IDs out of a million will naturally encounter a duplicate code.
2. **Uniqueness guarantee for Part 6 (`FIND`):** Mohalla codes act as unique identifiers when searching with `FIND code`. If two mohallas had the same code, `FIND` would become ambiguous and could never reliably locate the second mohalla.
3. **Deterministic match with the instructor's program:** If an ID tested during viva happens to trigger a collision, the "draw again" loop ensures the exact same random draws and exact same signatures as the instructor's reference program.
