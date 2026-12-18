# KAREZ-26 Development Log

> **Student Name:** Muhammad Bilal  
> **CMS ID:** `600757`  
> **Course:** Introduction to Computer Programming (Fall 2026 — NUST Balochistan Campus)

---

## Milestone Log

| Phase | Checkpoint | Focus / Work Completed | Verification & Issues Resolved |
|---|---|---|---|
| **Phase 1** | CP1 | Designed core constants, custom text utilities (`strLen`, `strCmp`, `strCopy`, `strToUpper`, `splitWords`, `textToInt`), and Part 0 LCG RNG + 13 personal parameters + rolling signature helper `addSig`. | Verified `P0 SIGNATURE = 663833860` on Demo ID `314159` and cross-checked all 13 hand calculations for CMS ID `600757` (`P0 = 70810419`). Confirmed 64-bit `long long` prevents 32-bit `int` overflow in `nextRandom`. |
| **Phase 2** | CP1 | Implemented Part 1 mohalla generation (unique code retry loop) and Part 2 sharing policies (`Policy A` selection sort on index array, reusable `applyLargestRemainder` for `Policy B`, custom `Policy C`, measures, and exact binary/linear searches). | Verified `P1 = 376914424` and `P2 = 732136310` on Demo ID `314159`. Refined `Policy C` to prioritize both Hospitals (`H`) and Schools (`S`) at 100% before proportional sharing among `R` and `F`, because CMS ID `600757` has 0 Hospitals and 3 Schools — yielding a distinct, balanced `Policy C` (`FULL=3, ZERO=0, MIN%=46, AVG%=56`). |
| **Phase 3** | CP2 | Implemented Part 3 recursive emergency tanker planner in all three versions (`tankerV1`, `tankerV2`, `tankerV3`) plus 4-request small test. | Verified `SAME ANSWER IN ALL VERSIONS: YES`, call counts (`65535 / 766 / 616` and `22` small-test calls on Demo ID `314159`, `P3 = 243227951`), and full 19-call tree for CMS ID `600757`. |
| **Phase 4** | CP3 | Implemented Part 4 valley map generation (raw heights, `SM`-round smoothing using temporary grid, valley shape with `myAbs`, wells, rocks, storm), direction table `DIR 0..7`, flow calculation, `findSinkMemo` & `findSinkNoMemo`, sink sorting, and `TESTMAP`. | Verified `P4 = 557694474` and calls `680 / 2544` on Demo ID `314159`, and `463 / 1572` on CMS ID `600757` (matching W4.2 formula $235 + 228 = 463$). |
| **Phase 5** | Final | Implemented Part 5 reservoir pipe network, `matMulMod` (`% 1000003`), iterative & recursive matrix exponentiation (`powerMatrixRec`), Kirchhoff's recursive determinant (`detRec`), recursive combination + DFS spanning-tree counter (`countPlansRec`, `visitResRec`), and `TESTPIPES`. | Verified `P5 = 829561596` (`415` plans, `8660` det calls, `1716` groups) on Demo ID `314159`, known Cayley answers `16` ($K_4$) and `125` ($K_5$), and `19` plans on CMS ID `600757`. |
| **Phase 6** | Final | Implemented Part 6 SMS run-length encoder/decoder with round-trip check, basin supply reusing `applyLargestRemainder`, case-insensitive binary-search `FIND`, and `switch`-based Control Room with all 5 exact error messages. | Verified `P6 = 932998850`, `FINAL = 931638508`, and `FIND ga-681` (4 comparisons) on Demo ID `314159`. Refactored into per-part runner functions (`runPart0`..`runPart6`) so every function stays strictly under 42 code lines (rule limit: 50) and `main` is 5 lines (rule limit: 30). Audited Section 9 compliance (0 forbidden headers/keywords, 0 warnings under `-Wall -Wextra -Werror`). |
