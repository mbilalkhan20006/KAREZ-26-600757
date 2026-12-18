# Part 6: Written Answers (W6) and By-Hand Task (H6)

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Part 6 Program Summary:** SMS Report length = `110`, SMS needed = `1`, Hash = `144297549`, `ROUND TRIP: OK`, Delivered = `880,710 L`, Cut off = `0`, Water left = `201,690 L`, `P6 SIGNATURE = 828651452`, `FINAL = 466360722`.

---

## W6.1 — Can Our Run-Length Rule Ever Make a Row Longer?

**Answer: NO**, our run-length encoding rule can **never** make a row longer than the original row.

### Explanation

Consider any maximal run of $k \ge 1$ identical consecutive characters:
- If $k = 1$: we write **only the character itself** (length $1 = k$). No count digit is written!
- If $k = 2$: we write `2` followed by the character (length $2 = k$).
- If $3 \le k \le 9$: we write 1 digit + 1 character = length $2 < k$.
- If $10 \le k \le 99$: we write 2 digits + 1 character = length $3 < k$.
- In general, for any $k \ge 2$, the number of decimal digits in $k$ plus $1$ is $\lfloor \log_{10} k \rfloor + 2 \le k$.

Because every single run encodes to a string of length **less than or equal to $k$**, the encoded row length is **always $\le$ the original row length** (in the worst case of alternating characters like `ABABAB`, it stays the exact same length).

---

## W6.2 — Why Encoding Breaks If a Map Contains Digits (and a Fix)

### Why It Breaks

Our decoder reads digits (`'0'`–`'9'`) as the **repeat count** before a basin character. If a basin symbol itself could be a digit (say `'2'` or `'5'`), the decoder cannot tell where the count stops and where the symbol begins. For example:
- Suppose a row contains three `'5'`s (`555`). It encodes to `35`.
- When decoding `35`, the decoder reads `3` and `5` both as count digits (`35`), finds no character after them (or treats the next basin letter as repeated 35 times!), corrupting the entire map.

### Suggested Fix

Place an explicit **escape/delimiter character** (or fixed separator) between the count and the symbol, or prefix every run count with a special marker character not used in the map (e.g., `*3:5` or `3#5`, or escape literal digits with a backslash like `3\5` for `555` and `\5` for a single `5`). With an escape character `\`, any unescaped digit is always a repeat count and any character immediately following `\` is always treated as a literal map symbol, making decoding 100% unambiguous.

---

## W6.3 — Feel: Moving Water Between Basins via Pipes and Who Should Pay

Looking at my Part 6 basin supply results for ID `600757`, the unfairness of relying only on local rain is striking:
- **Basin A** has `879,000 L` of rainwater — every mohalla in Basin A gets **100%**, and **`201,690 L`** sits unused as surplus!
- Meanwhile, **Basin C** holds five mohallas (`PT-825`, `OJ-492`, `JT-403`, `WO-261`, `QQ-160`) with `1,110,525 L` of demand, yet receives only `3,000 L` (**0%** each!).

### Fair Rule to Transfer Water Using the Part 5 Pipe Network

1. **Calculate surplus and deficit per basin:** A basin has a *surplus* if its water exceeds 100% of its mohallas' demand (like Basin A's `201,690 L` leftover), and a *deficit* if its mohallas are below the valley-wide average percentage.
2. **Route surplus along connected Part 5 pipes (starting with a spanning-tree pipe plan):** Move surplus water from donor basins (like Basin A) to connected deficit basins (like Basin C, E, F, B) along the shortest pipe path, prioritizing essential services (Hospitals/Schools) first and then lifting the **lowest-percentage deficit basins** upward using Policy B proportional sharing until either the surplus is exhausted or every connected basin reaches an equal share.
3. **Never drain a donor below its own local needs:** Only true surplus (above 100% local demand, or above the valley average when all basins are short) is exported.

### Who Should Pay for the Pipes, and Why?

The pipe network should be funded primarily by the **City / Provincial Government (public water utility taxes and development budget)**, supplemented by a **progressive water tariff** where large commercial farms and high-usage residential mohallas pay a slightly higher per-litre rate while basic household drinking water, schools, and hospitals remain subsidized. Clean water is a basic human right, and no neighbourhood chooses where the rain happens to fall — sharing infrastructure cost across the whole valley (with greater contribution from high-volume users and public funds) protects poorer, drier mohallas like Basin C from being punished for bad luck in rainfall.

---

## H6(a) — Encoding and Decoding Two Rows of My Basin Map by Hand

Let us take **Row 8** and **Row 9** from my Part 4 basin map (`C = 17` columns each):

### Row 8

- **Original 17 characters:**
  `F F F F G B B B B B B C C C C C C` (`FFFFGBBBBBBCCCCCC`)
- **Step-by-step RLE encoding:**
  - `FFFF` → 4 × `F` → `4F`
  - `G` → 1 × `G` → `G` (count 1 is omitted)
  - `BBBBBB` → 6 × `B` → `6B`
  - `CCCCCC` → 6 × `C` → `6C`
  - **Encoded Row 8:** **`4FG6B6C`** (7 chars vs. 17 original — saved 10 chars!)
- **Step-by-step decoding back:**
  - `4F` → `F F F F` (4 chars)
  - `G` (no preceding digit → count 1) → `G` (1 char)
  - `6B` → `B B B B B B` (6 chars)
  - `6C` → `C C C C C C` (6 chars)
  - **Decoded Row 8:** `F F F F G B B B B B B C C C C C C` (17 chars — **exact match!**)

### Row 9

- **Original 17 characters:**
  `F F F F G G B B B B B C C C C C #` (`FFFFGGBBBBBCCCCC#`)
- **Step-by-step RLE encoding:**
  - `FFFF` → 4 × `F` → `4F`
  - `GG` → 2 × `G` → `2G`
  - `BBBBB` → 5 × `B` → `5B`
  - `CCCCC` → 5 × `C` → `5C`
  - `#` → 1 × `#` → `#`
  - **Encoded Row 9:** **`4F2G5B5C#`** (9 chars vs. 17 original — saved 8 chars!)
- **Step-by-step decoding back:**
  - `4F` → `F F F F` (4 chars)
  - `2G` → `G G` (2 chars)
  - `5B` → `B B B B B` (5 chars)
  - `5C` → `C C C C C` (5 chars)
  - `#` (count 1) → `#` (1 char)
  - **Decoded Row 9:** `F F F F G G B B B B B C C C C C #` (17 chars — **exact match!**)

*(Both match my program's SMS report substring `.../4FG6B6C/4F2G5B5C#/...` in `runs/output1.txt`!)*

---

## H6(b) — Complete Program Structure Chart (`KAREZ_600757.cpp`)

> Draw one box for each function and an arrow from each caller to every function it calls. Below is the complete call hierarchy of all functions in `KAREZ_600757.cpp`.

```mermaid
flowchart TD
    MAIN["main"] --> CTRL["runControlRoom"]
    CTRL --> SPLIT["splitWords"]
    CTRL --> UPPER["strToUpper"]
    CTRL --> GCMD["getCommandCode"]
    CTRL --> EXEC["executeCommand"]
    GCMD --> SCMP["strCmp"]

    EXEC --> HELP["printHelp"]
    EXEC --> T2I["textToInt"]
    T2I --> SLEN["strLen"]
    EXEC --> P0["runPart0"]
    EXEC --> P1["runPart1"]
    EXEC --> P2["runPart2"]
    EXEC --> P3["runPart3"]
    EXEC --> P4["runPart4"]
    EXEC --> P5["runPart5"]
    EXEC --> P6["runPart6"]
    EXEC --> FIND["runFindCommand"]
    EXEC --> TMAP["handleTestMap"]
    EXEC --> TPIP["handleTestPipes"]
    EXEC --> ALL["runAllOrSign"]

    ALL --> P0
    ALL --> P1
    ALL --> P2
    ALL --> P3
    ALL --> P4
    ALL --> P5
    ALL --> P6
    ALL --> ASIG["addSig"]

    P0 --> CPAR["computeParams"]
    P0 --> ASIG

    P1 --> CPAR
    P1 --> GMOH["generateMohallas"]
    P1 --> SP1["computeSigP1"]
    P1 --> PP1["printPart1"]
    GMOH --> SPART["startPart"]
    GMOH --> RND["rnd"]
    GMOH --> CEX["codeExists"]
    GMOH --> SCPY["strCopy"]
    SPART --> NRND["nextRandom"]
    RND --> NRND
    CEX --> SCMP
    SP1 --> T2N["typeToNum"]
    SP1 --> ASIG
    PP1 --> T2N

    P2 --> CPAR
    P2 --> GMOH
    P2 --> SORD["sortPolicyAOrder"]
    P2 --> POLA["computePolicyA"]
    P2 --> ALR["applyLargestRemainder"]
    P2 --> POLC["computePolicyC"]
    P2 --> MEAS["computeMeasures"]
    P2 --> SDEM["sortDemandsAsc"]
    P2 --> BIN["binaryCountLE"]
    P2 --> LIN["linearCountLE"]
    P2 --> ASIG
    P2 --> PP2["printPart2"]
    SORD --> CBA["comesBeforeA"]
    CBA --> T2N
    POLC --> ALR

    P3 --> CPAR
    P3 --> GTNK["generateTanker"]
    P3 --> TV1["tankerV1 (recursive)"]
    P3 --> TV2["tankerV2 (recursive)"]
    P3 --> TV3["tankerV3 (recursive)"]
    P3 --> ASIG
    P3 --> PP3["printPart3"]
    GTNK --> SPART
    GTNK --> RND
    TV1 --> UBT["updateBestTanker"]
    TV2 --> UBT
    TV3 --> UBT

    P4 --> CPAR
    P4 --> GMAP["generateValleyMap"]
    P4 --> BBAS["buildBasins"]
    P4 --> SP4["computeSigP4"]
    P4 --> PHF["printHeightAndFlow"]
    P4 --> PBS["printBasinSummary"]
    GMAP --> SPART
    GMAP --> RND
    GMAP --> SMTH["smoothHeightMap"]
    GMAP --> MABS["myAbs"]
    BBAS --> CFLW["computeFlowMap"]
    BBAS --> SSINK["sortSinks"]
    BBAS --> FSM["findSinkMemo (recursive)"]
    BBAS --> FSN["findSinkNoMemo (recursive)"]
    CFLW --> GDIR["getDirOffsets"]
    SP4 --> ASIG

    P5 --> CPAR
    P5 --> GPIP["generatePipes"]
    P5 --> MMUL["matMulMod"]
    P5 --> PMAT["powerMatrixRec (recursive)"]
    P5 --> KIRC["computeKirchhoffPlans"]
    P5 --> CGRP["countPlansRec (recursive)"]
    P5 --> ASIG
    P5 --> PP5["printPart5"]
    GPIP --> SPART
    GPIP --> RND
    PMAT --> MMUL
    KIRC --> DET["detRec (recursive)"]
    CGRP --> VRES["visitResRec (recursive)"]

    P6 --> CPAR
    P6 --> GMOH
    P6 --> GMAP
    P6 --> BBAS
    P6 --> ERLE["encodeRLE"]
    P6 --> DRLE["decodeAndVerifyRLE"]
    P6 --> BSUP["computeBasinSupply"]
    P6 --> SP6["computeSigP6"]
    P6 --> PP6["printPart6"]
    ERLE --> ADIG["appendDigits"]
    BSUP --> ALR
    SP6 --> ASIG

    FIND --> CPAR
    FIND --> GMOH
    FIND --> SCPY
    FIND --> UPPER
    FIND --> SCMP

    TMAP --> SPLIT
    TMAP --> T2SI["textToSignedInt"]
    T2SI --> SLEN
    TMAP --> BBAS
    TMAP --> PHF
    TMAP --> PBS

    TPIP --> SPLIT
    TPIP --> UPPER
    TPIP --> KIRC
    TPIP --> CGRP
```

### Compact Function-to-Callees Summary Table (for Easy Hand Copying)

| Module | Function | Calls |
|---|---|---|
| **Core** | `main` | `runControlRoom` |
| **Core** | `runControlRoom` | `splitWords`, `strToUpper`, `getCommandCode`, `executeCommand` |
| **Core** | `executeCommand` | `printHelp`, `textToInt`, `runPart0`..`runPart6`, `runFindCommand`, `handleTestMap`, `handleTestPipes`, `runAllOrSign` |
| **Core** | `runAllOrSign` | `runPart0`..`runPart6`, `addSig` |
| **Text/Util** | `getCommandCode`, `codeExists` | `strCmp` |
| **Text/Util** | `textToInt`, `textToSignedInt` | `strLen` |
| **Part 0** | `startPart`, `rnd` | `nextRandom` |
| **Part 0** | `runPart0` | `computeParams`, `addSig` |
| **Part 1** | `runPart1` | `computeParams`, `generateMohallas`, `computeSigP1`, `printPart1` |
| **Part 1** | `generateMohallas` | `startPart`, `rnd`, `codeExists`, `strCopy` |
| **Part 1** | `computeSigP1` / `printPart1` | `typeToNum`, `addSig` |
| **Part 2** | `runPart2` | `computeParams`, `generateMohallas`, `sortPolicyAOrder`, `computePolicyA`, `applyLargestRemainder`, `computePolicyC`, `computeMeasures`, `sortDemandsAsc`, `binaryCountLE`, `linearCountLE`, `addSig`, `printPart2` |
| **Part 2** | `sortPolicyAOrder` → `comesBeforeA` | `typeToNum` |
| **Part 2** | `computePolicyC` | `applyLargestRemainder` |
| **Part 3** | `runPart3` | `computeParams`, `generateTanker`, `tankerV1`, `tankerV2`, `tankerV3`, `addSig`, `printPart3` |
| **Part 3** | `tankerV1`, `tankerV2`, `tankerV3` | *(self-recursive)*, `updateBestTanker` |
| **Part 4** | `runPart4` | `computeParams`, `generateValleyMap`, `buildBasins`, `computeSigP4`, `printHeightAndFlow`, `printBasinSummary` |
| **Part 4** | `generateValleyMap` | `startPart`, `rnd`, `smoothHeightMap`, `myAbs` |
| **Part 4** | `buildBasins` | `computeFlowMap` (`getDirOffsets`), `sortSinks`, `findSinkMemo` *(rec)*, `findSinkNoMemo` *(rec)* |
| **Part 5** | `runPart5` | `computeParams`, `generatePipes` (`startPart`, `rnd`), `matMulMod`, `powerMatrixRec` *(rec, `matMulMod`)*, `computeKirchhoffPlans` (`detRec` *rec*), `countPlansRec` *(rec, `visitResRec` rec)*, `addSig`, `printPart5` |
| **Part 6** | `runPart6` | `computeParams`, `generateMohallas`, `generateValleyMap`, `buildBasins`, `encodeRLE` (`appendDigits`), `decodeAndVerifyRLE`, `computeBasinSupply` (`applyLargestRemainder`), `computeSigP6` (`addSig`), `printPart6` |
| **Part 6** | `runFindCommand` | `computeParams`, `generateMohallas`, `strCopy`, `strToUpper`, `strCmp` |
| **Part 6** | `handleTestMap` | `splitWords`, `textToSignedInt`, `buildBasins`, `printHeightAndFlow`, `printBasinSummary` |
| **Part 6** | `handleTestPipes` | `splitWords`, `strToUpper`, `computeKirchhoffPlans`, `countPlansRec` |
