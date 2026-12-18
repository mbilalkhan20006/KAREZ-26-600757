# H0: Personal Parameter Sheet (By Hand Reference)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Course:** Introduction to Computer Programming (BSCS / BS AI, Fall 2026 — NUST Balochistan Campus)  
> **Note for Hard-Copy Submission (Section 11.2):** Copy this one-page calculation sheet in your own handwriting (blue or black pen) on A4 paper, write your name and CMS ID at the top, and sign at the bottom.

---

## Student ID

Last six digits of CMS ID `600757`:

$$\text{ID} = 600757$$

---

## Step-by-Step Computation of All 13 Parameters

All divisions `/` are C++ integer divisions (truncating toward zero) and `%` is the remainder.

| # | Parameter | Meaning | Formula | Step-by-Step Working | Value |
|:-:|:---:|---|---|---|---:|
| 1 | **N** | Number of mohallas | `12 + ID % 7` | $600757 = 7 \times 85822 + 3 \implies 600757 \bmod 7 = 3$; $12 + 3 = 15$ | **15** |
| 2 | **PCT** | Percent of demand available | `40 + ID % 31` | $600757 = 31 \times 19379 + 8 \implies 600757 \bmod 31 = 8$; $40 + 8 = 48$ | **48** |
| 3 | **VAR** | Rule inside Policy A (0 or 1) | `ID % 2` | $600757 = 2 \times 300378 + 1 \implies 600757 \bmod 2 = 1$ | **1** |
| 4 | **M** | Number of tanker requests | `10 + ID % 6` | $600757 = 6 \times 100126 + 1 \implies 600757 \bmod 6 = 1$; $10 + 1 = 11$ | **11** |
| 5 | **Q** | Tanker capacity (litres) | `12000 + 500 * (ID % 13)` | $600757 = 13 \times 46212 + 1 \implies 600757 \bmod 13 = 1$; $12000 + 500 \times 1 = 12500$ | **12500** |
| 6 | **R** | Rows of the valley map | `12 + ID % 5` | $600757 = 5 \times 120151 + 2 \implies 600757 \bmod 5 = 2$; $12 + 2 = 14$ | **14** |
| 7 | **C** | Columns of the valley map | `16 + (ID / 10) % 7` | $600757 / 10 = 60075$; $60075 = 7 \times 8582 + 1 \implies 1$; $16 + 1 = 17$ | **17** |
| 8 | **SM** | Smoothing rounds | `5 + (ID / 100) % 3` | $600757 / 100 = 6007$; $6007 = 3 \times 2002 + 1 \implies 1$; $5 + 1 = 6$ | **6** |
| 9 | **DIR** | Direction order (Part 4) | `ID % 8` | $600757 = 8 \times 75094 + 5 \implies 600757 \bmod 8 = 5$ (`W S E N`) | **5** |
| 10 | **KW** | Number of wells | `2 + (ID / 1000) % 3` | $600757 / 1000 = 600$; $600 = 3 \times 200 + 0 \implies 0$; $2 + 0 = 2$ | **2** |
| 11 | **KB** | Number of rock cells | `3 + (ID / 10000) % 4` | $600757 / 10000 = 60$; $60 = 4 \times 15 + 0 \implies 0$; $3 + 0 = 3$ | **3** |
| 12 | **NR** | Number of reservoirs | `6 + (ID / 7) % 3` | $600757 / 7 = 85822$; $85822 = 3 \times 28607 + 1 \implies 1$; $6 + 1 = 7$ | **7** |
| 13 | **K** | Walk length (Part 5) | `20 + ID % 11` | $600757 = 11 \times 54614 + 3 \implies 600757 \bmod 11 = 3$; $20 + 3 = 23$ | **23** |

---

## Program Verification Check

Running `KAREZ_600757.cpp` with `ID 600757` produces the exact same 13 values and:

```text
P0 SIGNATURE = 70810419
```

---

**Signature (sign on handwritten sheet):** `________________________`  
**Name:** Muhammad Bilal | **CMS ID:** 600757
