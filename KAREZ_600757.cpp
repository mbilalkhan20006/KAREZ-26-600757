#include <iostream>
#include <iomanip>

using namespace std;

// Global compile-time constants (no mutable global variables allowed)
const int MAX_N = 25;
const int MAX_M = 20;
const int MAX_R = 25;
const int MAX_C = 30;
const int MAX_NR = 12;
const int MAX_PIPES = 70;
const int MAX_BASINS = 60;
const int MAX_LINE = 101;
const int MAX_WORDS = 35;
const int MAX_REPORT = 2000;
const long long SIG_MOD = 1000000007LL;
const long long WALK_MOD = 1000003LL;
const long long RNG_A = 48271LL;
const long long RNG_M = 2147483647LL;

// ==================== Function Prototypes ====================
// Utility and custom text functions
int myAbs(int x);
int strLen(const char s[]);
int strCmp(const char a[], const char b[]);
void strCopy(char dst[], const char src[]);
void strToUpper(char s[]);
int splitWords(const char line[], char words[][MAX_LINE], int maxW);
bool textToInt(const char s[], int &val);
bool textToSignedInt(const char s[], int &val);

// Part 0: RNG, parameters and signatures
long long nextRandom(long long &state);
long long rnd(long long &state, long long lo, long long hi);
void startPart(long long &state, int id, int p);
void addSig(long long &sig, long long x);
void computeParams(int id, int params[]);
long long runPart0(int id, bool show);

// Part 1: Mohallas
int typeToNum(char t);
bool codeExists(const char codes[][7], int count, const char cand[]);
void generateMohallas(int id, int N, char mType[], int mSize[], char mCode[][7],
                      int mLR[], int mLC[], long long mDem[], long long &totalD);
long long computeSigP1(int N, const char mType[], const int mSize[],
                       const char mCode[][7], const int mLR[], const int mLC[],
                       const long long mDem[], long long totalD);
void printPart1(int N, const char mType[], const int mSize[], const char mCode[][7],
                const int mLR[], const int mLC[], const long long mDem[],
                long long totalD, long long sigP1);
long long runPart1(int id, bool show);

// Part 2: Water sharing and searching
bool comesBeforeA(int a, int b, int varRule, const char mType[],
                  const long long mDem[]);
void sortPolicyAOrder(int N, int varRule, const char mType[],
                      const long long mDem[], int order[]);
void computePolicyA(int N, long long V, const int order[],
                    const long long mDem[], long long allocA[]);
void applyLargestRemainder(int count, long long water, const int idxs[],
                           const long long mDem[], long long alloc[]);
void computePolicyC(int N, long long V, const char mType[],
                    const long long mDem[], long long allocC[]);
void computeMeasures(int N, const long long mDem[], const long long alloc[],
                     long long meas[]);
void sortDemandsAsc(int N, const long long mDem[], long long sorted[]);
int binaryCountLE(int N, const long long sorted[], long long X, int &cmps);
int linearCountLE(int N, const long long sorted[], long long X, int &cmps);
void printPart2(int N, long long V, const int orderA[], const long long mDem[],
                const long long allocA[], const long long allocB[],
                const long long allocC[], const long long mA[],
                const long long mB[], const long long mC[],
                const long long sRes[][4], long long sigP2);
long long runPart2(int id, bool show);

// Part 3: Emergency tanker
void generateTanker(int id, int M, int s[], int p[]);
void updateBestTanker(int M, int curL, int curP, const int curPick[],
                      int &bestL, int &bestP, int bestPick[]);
void tankerV1(int idx, int M, int Q, const int s[], const int p[],
              int curL, int curP, int curPick[], int &bestL, int &bestP,
              int bestPick[], long long &calls);
void tankerV2(int idx, int M, int Q, const int s[], const int p[],
              int curL, int curP, int curPick[], int &bestL, int &bestP,
              int bestPick[], long long &calls);
void tankerV3(int idx, int M, int Q, const int s[], const int p[],
              const int sufP[], int curL, int curP, int curPick[],
              int &bestL, int &bestP, int bestPick[], long long &calls);
void printPart3(int M, const int s[], const int p[], const int bestPick[],
                int bestL, int bestP, const long long calls[], bool sameAll,
                int q4, const int smPick[], int smL, int smP,
                long long smCalls, long long sigP3);
long long runPart3(int id, bool show);

// Part 4: Valley height map, flow and basins
void getDirOffsets(int dirCode, int dr[], int dc[], char dArrow[]);
void smoothHeightMap(int R, int C, int SM, int h[][MAX_C]);
void generateValleyMap(int id, int R, int C, int SM, int KW, int KB,
                       int h[][MAX_C], int cellType[][MAX_C], int rain[][MAX_C]);
void computeFlowMap(int R, int C, int dirCode, const int h[][MAX_C],
                    const int cellType[][MAX_C], int nextR[][MAX_C],
                    int nextC[][MAX_C], char flowMap[][MAX_C]);
void findSinkMemo(int r, int c, const int nextR[][MAX_C], const int nextC[][MAX_C],
                  int memoR[][MAX_C], int memoC[][MAX_C],
                  int &sr, int &sc, long long &calls);
void findSinkNoMemo(int r, int c, const int nextR[][MAX_C], const int nextC[][MAX_C],
                    int &sr, int &sc, long long &calls);
void sortSinks(int numBasins, int bSinkR[], int bSinkC[],
               int bSinkH[], int bIsWell[]);
void buildBasins(int R, int C, int dirCode, const int h[][MAX_C],
                 const int cellType[][MAX_C], const int rain[][MAX_C],
                 char flowMap[][MAX_C], char basinMap[][MAX_C], int &numBasins,
                 char bName[], int bSinkR[], int bSinkC[], int bSinkH[],
                 int bIsWell[], int bCells[], long long bWater[],
                 long long &callsMemo, long long &callsNoMemo);
long long computeSigP4(int R, int C, const int h[][MAX_C],
                       const char basinMap[][MAX_C], int numBasins,
                       const int bSinkR[], const int bSinkC[],
                       const int bCells[], const long long bWater[],
                       long long callsMemo, long long callsNoMemo);
void printHeightAndFlow(int R, int C, const int h[][MAX_C],
                        const char flowMap[][MAX_C], const char basinMap[][MAX_C],
                        bool showHeights);
void printBasinSummary(int numBasins, const char bName[], const int bSinkR[],
                       const int bSinkC[], const int bSinkH[], const int bIsWell[],
                       const int bCells[], const long long bWater[],
                       long long callsMemo, long long callsNoMemo,
                       bool showSig, long long sigP4);
long long runPart4(int id, bool show);

// Part 5: Reservoir pipe network
void generatePipes(int id, int NR, int A[][MAX_NR], int &numPipes,
                   int pipeU[], int pipeV[]);
void matMulMod(int NR, const long long X[][MAX_NR], const long long Y[][MAX_NR],
               long long Z[][MAX_NR], long long modVal);
void powerMatrixRec(int NR, const long long A[][MAX_NR], int k,
                    long long res[][MAX_NR], int &mults);
long long detRec(int s, const long long m[][MAX_NR], long long &calls);
void visitResRec(int u, int NR, const int adj[][MAX_NR], int vis[]);
void countPlansRec(int idx, int picked, int NR, int numPipes,
                   const int pipeU[], const int pipeV[], int adj[][MAX_NR],
                   long long &groups, long long &plans);
long long computeKirchhoffPlans(int NR, const int A[][MAX_NR], long long &detCalls);
void printPart5(int NR, int numPipes, const int pipeU[], const int pipeV[],
                const int A[][MAX_NR], const long long a2Diag[],
                const long long W[][MAX_NR], int mults1, int mults2,
                long long plansDet, long long detCalls, long long groupsChecked,
                long long plansGroup, long long sigP5);
long long runPart5(int id, bool show);

// Part 6: Control room, SMS report, basin supply and tests
void appendDigits(char buf[], int &pos, int num);
void encodeRLE(int R, int C, int id, const char basinMap[][MAX_C], char report[],
               int &repLen, int &smsNeeded, long long &repHash);
bool decodeAndVerifyRLE(int R, int C, const char report[],
                        const char basinMap[][MAX_C]);
void computeBasinSupply(int N, int R, int C, const int mLR[], const int mLC[],
                        const long long mDem[], const char basinMap[][MAX_C],
                        int numBasins, const char bName[],
                        const long long bWater[], char mBasin[],
                        long long mRecv[], long long &totDeliv,
                        int &cutOffCnt, long long &waterLeft);
long long computeSigP6(int N, int repLen, int smsNeeded, long long repHash,
                       const char mBasin[], const long long mRecv[],
                       long long totDeliv, long long waterLeft);
void printPart6(int N, const char mCode[][7], const long long mDem[],
                const char report[], int repLen, int smsNeeded, long long repHash,
                bool roundTripOk, const char mBasin[], const long long mRecv[],
                long long totDeliv, int cutOffCnt, long long waterLeft,
                long long sigP6);
long long runPart6(int id, bool show);
void runFindCommand(int id, const char query[]);
void handleTestMap(int dirCode, int r, int c);
void handleTestPipes(int n, int m);
void runAllOrSign(int id, bool showParts);
int getCommandCode(const char word[]);
void printHelp();
bool executeCommand(int cmd, char words[][MAX_LINE], int wc, bool &hasID, int &id);
void runControlRoom();

// ==================== Utility & Text Functions ====================

// Returns the absolute value of an integer without using <cmath>.
// Inputs: integer x. Output: non-negative absolute value of x.
int myAbs(int x) {
    return (x < 0) ? -x : x;
}

// Computes the length of a null-terminated character array.
// Inputs: C-string s. Output: number of characters before '\0'.
int strLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

// Compares two C-strings lexicographically.
// Inputs: C-strings a and b. Output: negative if a<b, 0 if equal, positive if a>b.
int strCmp(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return (int)a[i] - (int)b[i];
        i++;
    }
    return (int)a[i] - (int)b[i];
}

// Copies characters from source C-string to destination C-string.
// Inputs: source src. Output: destination dst filled with copy of src.
void strCopy(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Converts all lowercase English letters in a C-string to uppercase in place.
// Inputs/Output: character array s modified to uppercase.
void strToUpper(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - 'a' + 'A');
        }
    }
}

// Splits an input line separated by spaces/tabs into individual words.
// Inputs: line and maxW capacity. Output: words array and count of words extracted.
int splitWords(const char line[], char words[][MAX_LINE], int maxW) {
    int w = 0, i = 0;
    while (line[i] != '\0' && w < maxW) {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (line[i] == '\0') break;
        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' &&
               line[i] != '\t' && line[i] != '\r') {
            words[w][j++] = line[i++];
        }
        words[w][j] = '\0';
        w++;
    }
    return w;
}

// Converts a non-negative digit-only string (at most 9 digits) into an int.
// Inputs: C-string s. Outputs: returns true if valid and sets val via reference.
bool textToInt(const char s[], int &val) {
    int len = strLen(s);
    if (len == 0 || len > 9) return false;
    long long num = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        num = num * 10LL + (s[i] - '0');
    }
    val = (int)num;
    return true;
}

// Converts an optional-sign integer string (used for TESTMAP heights) to int.
// Inputs: C-string s. Outputs: returns true if valid and sets val via reference.
bool textToSignedInt(const char s[], int &val) {
    int idx = 0, sign = 1;
    if (s[0] == '-') {
        sign = -1;
        idx = 1;
    }
    int len = strLen(s) - idx;
    if (len <= 0 || len > 9) return false;
    long long num = 0;
    for (int i = idx; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        num = num * 10LL + (s[i] - '0');
    }
    val = sign * (int)num;
    return true;
}

// ==================== Part 0: Personal Data & RNG ====================

// Advances the linear congruential random number generator by one step.
// Inputs/Output: state updated by reference; returns the new state value.
long long nextRandom(long long &state) {
    state = (state * RNG_A) % RNG_M;
    return state;
}

// Generates a deterministic pseudo-random integer in the range [lo, hi].
// Inputs: generator state (by reference), lower bound lo, upper bound hi.
long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Initializes generator state for a specific part and performs 10 warm-up calls.
// Inputs: CMS ID and part number p. Output: warmed-up state via reference.
void startPart(long long &state, int id, int p) {
    state = (long long)id * 10LL + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// Updates a rolling polynomial signature with one non-negative value x.
// Inputs: value x. Input/Output: signature sig updated by reference.
void addSig(long long &sig, long long x) {
    sig = (sig * 31LL + x) % SIG_MOD;
}

// Computes all 13 personal parameters from the 6-digit CMS ID.
// Inputs: id. Output: params[0..12] filled in table order (N first, K last).
void computeParams(int id, int params[]) {
    params[0] = 12 + id % 7;                 // N
    params[1] = 40 + id % 31;                // PCT
    params[2] = id % 2;                      // VAR
    params[3] = 10 + id % 6;                 // M
    params[4] = 12000 + 500 * (id % 13);     // Q
    params[5] = 12 + id % 5;                 // R
    params[6] = 16 + (id / 10) % 7;          // C
    params[7] = 5 + (id / 100) % 3;          // SM
    params[8] = id % 8;                      // DIR
    params[9] = 2 + (id / 1000) % 3;         // KW
    params[10] = 3 + (id / 10000) % 4;       // KB
    params[11] = 6 + (id / 7) % 3;           // NR
    params[12] = 20 + id % 11;               // K
}

// Computes Part 0 parameters and P0 signature, printing them if show is true.
// Inputs: id and show flag. Output: returns P0 signature.
long long runPart0(int id, bool show) {
    int params[13];
    computeParams(id, params);
    long long sig = 0;
    for (int i = 0; i < 13; i++) addSig(sig, params[i]);
    if (show) {
        const char names[13][4] = {
            "N", "PCT", "VAR", "M", "Q", "R", "C",
            "SM", "DIR", "KW", "KB", "NR", "K"
        };
        cout << "=== PART 0: PERSONAL PARAMETERS (ID "
             << setfill('0') << setw(6) << id << setfill(' ') << ") ===\n";
        for (int i = 0; i < 13; i++) {
            cout << left << setw(5) << names[i] << "= " << params[i] << "\n";
        }
        cout << right << "P0 SIGNATURE = " << sig << "\n";
    }
    return sig;
}

// ==================== Part 1: The People of the Valley ====================

// Maps a mohalla type letter to its priority/signature code (H=1, S=2, R=3, F=4).
// Inputs: type letter t. Output: numeric type code 1..4.
int typeToNum(char t) {
    if (t == 'H') return 1;
    if (t == 'S') return 2;
    if (t == 'R') return 3;
    return 4;
}

// Checks whether a candidate mohalla code already exists among earlier mohallas.
// Inputs: existing codes array, count of earlier mohallas, candidate code.
bool codeExists(const char codes[][7], int count, const char cand[]) {
    for (int i = 0; i < count; i++) {
        if (strCmp(codes[i], cand) == 0) return true;
    }
    return false;
}

// Generates all N mohallas in the exact random-draw order required by Part 1.
// Inputs: id, N. Outputs: type, size, code, location, demand arrays and totalD.
void generateMohallas(int id, int N, char mType[], int mSize[], char mCode[][7],
                      int mLR[], int mLC[], long long mDem[], long long &totalD) {
    long long st = 0;
    startPart(st, id, 1);
    totalD = 0;
    for (int i = 0; i < N; i++) {
        long long t = rnd(st, 1, 100);
        int lo = 300, hi = 6000;
        long long rate = 75;
        if (t <= 8)       { mType[i] = 'H'; lo = 50;  hi = 400;  rate = 120;  }
        else if (t <= 20) { mType[i] = 'S'; lo = 200; hi = 1500; rate = 20;   }
        else if (t <= 40) { mType[i] = 'F'; lo = 5;   hi = 60;   rate = 3000; }
        else              { mType[i] = 'R'; }
        mSize[i] = (int)rnd(st, lo, hi);
        char cand[7];
        do {
            cand[0] = (char)('A' + rnd(st, 0, 25));
            cand[1] = (char)('A' + rnd(st, 0, 25));
            int num = (int)rnd(st, 100, 999);
            cand[2] = '-';
            cand[3] = (char)('0' + num / 100);
            cand[4] = (char)('0' + (num / 10) % 10);
            cand[5] = (char)('0' + num % 10);
            cand[6] = '\0';
        } while (codeExists(mCode, i, cand));
        strCopy(mCode[i], cand);
        mLR[i] = (int)rnd(st, 0, 99);
        mLC[i] = (int)rnd(st, 0, 99);
        mDem[i] = (long long)mSize[i] * rate;
        totalD += mDem[i];
    }
}

// Computes the Part 1 signature over all mohalla fields and total demand D.
// Inputs: N, mohalla arrays, totalD. Output: P1 signature value.
long long computeSigP1(int N, const char mType[], const int mSize[],
                       const char mCode[][7], const int mLR[], const int mLC[],
                       const long long mDem[], long long totalD) {
    long long s = 0;
    for (int i = 0; i < N; i++) {
        addSig(s, typeToNum(mType[i]));
        addSig(s, mSize[i]);
        for (int k = 0; k < 6; k++) addSig(s, (int)mCode[i][k]);
        addSig(s, mLR[i]);
        addSig(s, mLC[i]);
        addSig(s, mDem[i]);
    }
    addSig(s, totalD);
    return s;
}

// Prints the mohalla table, per-type totals (H, S, R, F), total D, and P1 sig.
// Inputs: N, mohalla arrays, totalD, sigP1. Output: formatted Part 1 report.
void printPart1(int N, const char mType[], const int mSize[], const char mCode[][7],
                const int mLR[], const int mLC[], const long long mDem[],
                long long totalD, long long sigP1) {
    cout << "=== PART 1: THE PEOPLE OF THE VALLEY ===\n";
    cout << setw(3) << "#" << "  " << setw(6) << "Code" << "  " << setw(4) << "Type"
         << "  " << setw(6) << "Size" << "  " << setw(10) << "Demand"
         << "  " << "Location\n";
    int cnt[4] = {0, 0, 0, 0};
    long long sumT[4] = {0, 0, 0, 0};
    for (int i = 0; i < N; i++) {
        int ti = typeToNum(mType[i]) - 1;
        cnt[ti]++;
        sumT[ti] += mDem[i];
        cout << setw(3) << (i + 1) << "  " << setw(6) << mCode[i] << "  "
             << setw(4) << mType[i] << "  " << setw(6) << mSize[i] << "  "
             << setw(10) << mDem[i] << "  (" << mLR[i] << ", " << mLC[i] << ")\n";
    }
    const char labels[4] = {'H', 'S', 'R', 'F'};
    cout << "By type (H, S, R, F):\n";
    for (int k = 0; k < 4; k++) {
        cout << "  Type " << labels[k] << ": " << cnt[k]
             << " mohallas, demand = " << sumT[k] << " litres\n";
    }
    cout << "Total valley demand D = " << totalD << " litres\n";
    cout << "P1 SIGNATURE = " << sigP1 << "\n";
}

// Runs Part 1 for the given ID, optionally prints output, and returns P1 sig.
// Inputs: id and show flag. Output: returns P1 signature.
long long runPart1(int id, bool show) {
    int params[13];
    computeParams(id, params);
    char mType[MAX_N], mCode[MAX_N][7];
    int mSize[MAX_N], mLR[MAX_N], mLC[MAX_N];
    long long mDem[MAX_N], totalD = 0;
    generateMohallas(id, params[0], mType, mSize, mCode, mLR, mLC, mDem, totalD);
    long long sig = computeSigP1(params[0], mType, mSize, mCode, mLR, mLC, mDem, totalD);
    if (show) {
        printPart1(params[0], mType, mSize, mCode, mLR, mLC, mDem, totalD, sig);
    }
    return sig;
}

// ==================== Part 2: Sharing the Water Fairly ====================

// Determines if mohalla index a precedes mohalla index b under Policy A rules.
// Inputs: indices a, b, varRule (0 or 1), mType[], mDem[]. Output: bool result.
bool comesBeforeA(int a, int b, int varRule, const char mType[],
                  const long long mDem[]) {
    int ta = typeToNum(mType[a]), tb = typeToNum(mType[b]);
    if (ta != tb) return ta < tb;
    if (mDem[a] != mDem[b]) {
        return (varRule == 0) ? (mDem[a] < mDem[b]) : (mDem[a] > mDem[b]);
    }
    return a < b;
}

// Builds the Policy A serving order using selection sort without altering data.
// Inputs: N, varRule, mType[], mDem[]. Output: sorted 0-based indices in order[].
void sortPolicyAOrder(int N, int varRule, const char mType[],
                      const long long mDem[], int order[]) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            if (comesBeforeA(order[j], order[best], varRule, mType, mDem)) {
                best = j;
            }
        }
        int tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }
}

// Allocates available water V following the sorted Policy A serving order.
// Inputs: N, V, order[], mDem[]. Output: allocA[0..N-1].
void computePolicyA(int N, long long V, const int order[],
                    const long long mDem[], long long allocA[]) {
    long long rem = V;
    for (int i = 0; i < N; i++) {
        int idx = order[i];
        long long give = (rem >= mDem[idx]) ? mDem[idx] : rem;
        allocA[idx] = give;
        rem -= give;
    }
}

// Shares a given water amount proportionally using the largest remainder method.
// Inputs: count of selected mohallas, water, idxs[] (increasing), mDem[].
// Output: alloc[] filled at each selected index idxs[k].
void applyLargestRemainder(int count, long long water, const int idxs[],
                           const long long mDem[], long long alloc[]) {
    long long totalD = 0, rem[MAX_N], sumBase = 0;
    int used[MAX_N];
    for (int k = 0; k < count; k++) totalD += mDem[idxs[k]];
    for (int k = 0; k < count; k++) {
        int idx = idxs[k];
        alloc[idx] = (water * mDem[idx]) / totalD;
        rem[k] = (water * mDem[idx]) % totalD;
        used[k] = 0;
        sumBase += alloc[idx];
    }
    long long left = water - sumBase;
    for (long long e = 0; e < left; e++) {
        int best = -1;
        for (int k = 0; k < count; k++) {
            if (!used[k] && (best == -1 || rem[k] > rem[best] ||
                (rem[k] == rem[best] && idxs[k] < idxs[best]))) {
                best = k;
            }
        }
        if (best != -1) {
            alloc[idxs[best]]++;
            used[best] = 1;
        }
    }
}

// Custom Policy C: Guarantees Hospitals (H) and Schools (S) 100% demand first
// (if V allows), then shares remaining water proportionally (Policy B) among R & F.
// Inputs: N, V, mType[], mDem[]. Output: allocC[0..N-1].
void computePolicyC(int N, long long V, const char mType[],
                    const long long mDem[], long long allocC[]) {
    int pIdx[MAX_N], oIdx[MAX_N], pCnt = 0, oCnt = 0;
    long long pDem = 0;
    for (int i = 0; i < N; i++) {
        allocC[i] = 0;
        if (mType[i] == 'H' || mType[i] == 'S') {
            pIdx[pCnt++] = i;
            pDem += mDem[i];
        } else {
            oIdx[oCnt++] = i;
        }
    }
    if (pCnt > 0 && pDem >= V) {
        applyLargestRemainder(pCnt, V, pIdx, mDem, allocC);
        return;
    }
    for (int k = 0; k < pCnt; k++) allocC[pIdx[k]] = mDem[pIdx[k]];
    long long remWater = V - pDem;
    if (oCnt > 0 && remWater > 0) {
        applyLargestRemainder(oCnt, remWater, oIdx, mDem, allocC);
    }
}

// Computes FULL, ZERO, MIN%, and AVG% for a given allocation array.
// Inputs: N, mDem[], alloc[]. Output: meas[0..3] (FULL, ZERO, MIN%, AVG%).
void computeMeasures(int N, const long long mDem[], const long long alloc[],
                     long long meas[]) {
    long long fullCnt = 0, zeroCnt = 0, minPct = 101, sumPct = 0;
    for (int i = 0; i < N; i++) {
        if (alloc[i] == mDem[i]) fullCnt++;
        if (alloc[i] == 0) zeroCnt++;
        long long pct = (alloc[i] * 100LL) / mDem[i];
        if (pct < minPct) minPct = pct;
        sumPct += pct;
    }
    meas[0] = fullCnt;
    meas[1] = zeroCnt;
    meas[2] = minPct;
    meas[3] = sumPct / N;
}

// Copies mohalla demands and sorts the copy in ascending order via insertion sort.
// Inputs: N, mDem[]. Output: sorted[0..N-1] in non-decreasing order.
void sortDemandsAsc(int N, const long long mDem[], long long sorted[]) {
    for (int i = 0; i < N; i++) sorted[i] = mDem[i];
    for (int i = 1; i < N; i++) {
        long long key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }
}

// Counts demands <= X in a sorted array using exact binary search rules.
// Inputs: N, sorted[], threshold X. Outputs: returns count and sets cmps.
int binaryCountLE(int N, const long long sorted[], long long X, int &cmps) {
    int lo = 0, hi = N;
    cmps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        cmps++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Counts demands <= X in a sorted array using exact linear search rules.
// Inputs: N, sorted[], threshold X. Outputs: returns count and sets cmps.
int linearCountLE(int N, const long long sorted[], long long X, int &cmps) {
    int pos = 0;
    cmps = 0;
    while (pos < N) {
        cmps++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

// Prints Part 2 water sharing results, measures, search comparisons, and P2 sig.
// Inputs: N, V, orderA, demands, allocations, measures, sRes, sigP2.
void printPart2(int N, long long V, const int orderA[], const long long mDem[],
                const long long allocA[], const long long allocB[],
                const long long allocC[], const long long mA[],
                const long long mB[], const long long mC[],
                const long long sRes[][4], long long sigP2) {
    cout << "=== PART 2: SHARING THE WATER FAIRLY ===\n";
    cout << "Available water V = " << V << " litres\n";
    cout << "Policy A serving order:";
    for (int i = 0; i < N; i++) cout << " " << (orderA[i] + 1);
    cout << "\n";
    cout << setw(3) << "#" << "  " << setw(10) << "Demand" << "  "
         << setw(10) << "Policy A" << "  " << setw(10) << "Policy B" << "  "
         << setw(10) << "Policy C\n";
    for (int i = 0; i < N; i++) {
        cout << setw(3) << (i + 1) << "  " << setw(10) << mDem[i] << "  "
             << setw(10) << allocA[i] << "  " << setw(10) << allocB[i] << "  "
             << setw(10) << allocC[i] << "\n";
    }
    cout << "Measures:\n";
    cout << "  Policy A: FULL=" << mA[0] << ", ZERO=" << mA[1]
         << ", MIN%=" << mA[2] << ", AVG%=" << mA[3] << "\n";
    cout << "  Policy B: FULL=" << mB[0] << ", ZERO=" << mB[1]
         << ", MIN%=" << mB[2] << ", AVG%=" << mB[3] << "\n";
    cout << "  Policy C: FULL=" << mC[0] << ", ZERO=" << mC[1]
         << ", MIN%=" << mC[2] << ", AVG%=" << mC[3] << "\n";
    cout << "Demand threshold searches (count <= X):\n";
    for (int k = 0; k < 3; k++) {
        cout << "  X" << (k + 1) << " = " << sRes[k][0]
             << ": answer=" << sRes[k][1] << ", binary=" << sRes[k][2]
             << " comps, linear=" << sRes[k][3] << " comps\n";
    }
    cout << "P2 SIGNATURE = " << sigP2 << "\n";
}

// Runs Part 2 policies, measures, searches, optional print, and returns P2 sig.
// Inputs: id and show flag. Output: returns P2 signature.
long long runPart2(int id, bool show) {
    int params[13], mSize[MAX_N], mLR[MAX_N], mLC[MAX_N], orderA[MAX_N], idxs[MAX_N];
    char mType[MAX_N], mCode[MAX_N][7];
    long long mDem[MAX_N], aA[MAX_N], aB[MAX_N], aC[MAX_N], sorted[MAX_N];
    long long mA[4], mB[4], mC[4], sRes[3][4], totalD = 0, sig = 0;
    computeParams(id, params);
    int N = params[0];
    generateMohallas(id, N, mType, mSize, mCode, mLR, mLC, mDem, totalD);
    long long V = (totalD * (long long)params[1]) / 100LL;
    sortPolicyAOrder(N, params[2], mType, mDem, orderA);
    computePolicyA(N, V, orderA, mDem, aA);
    for (int i = 0; i < N; i++) idxs[i] = i;
    applyLargestRemainder(N, V, idxs, mDem, aB);
    computePolicyC(N, V, mType, mDem, aC);
    computeMeasures(N, mDem, aA, mA);
    computeMeasures(N, mDem, aB, mB);
    computeMeasures(N, mDem, aC, mC);
    sortDemandsAsc(N, mDem, sorted);
    long long xs[3] = {V / N, 50000LL, 250000LL};
    addSig(sig, V);
    for (int i = 0; i < N; i++) addSig(sig, aA[i]);
    for (int i = 0; i < N; i++) addSig(sig, aB[i]);
    for (int k = 0; k < 4; k++) addSig(sig, mA[k]);
    for (int k = 0; k < 4; k++) addSig(sig, mB[k]);
    for (int k = 0; k < 3; k++) {
        int bC = 0, lC = 0;
        int ans = binaryCountLE(N, sorted, xs[k], bC);
        linearCountLE(N, sorted, xs[k], lC);
        sRes[k][0] = xs[k]; sRes[k][1] = ans; sRes[k][2] = bC; sRes[k][3] = lC;
        addSig(sig, xs[k]); addSig(sig, ans); addSig(sig, bC); addSig(sig, lC);
    }
    if (show) printPart2(N, V, orderA, mDem, aA, aB, aC, mA, mB, mC, sRes, sig);
    return sig;
}

// ==================== Part 3: The Emergency Tanker ====================

// Generates M emergency tanker requests (size and priority) using Part 3 RNG.
// Inputs: id, M. Outputs: sizes s[0..M-1] and priorities p[0..M-1].
void generateTanker(int id, int M, int s[], int p[]) {
    long long st = 0;
    startPart(st, id, 3);
    for (int j = 0; j < M; j++) {
        s[j] = (int)rnd(st, 10, 90) * 100;
        p[j] = (int)rnd(st, 1, 9);
    }
}

// Replaces the best tanker group only if the candidate group is strictly better.
// Inputs: M, curL, curP, curPick[]. Outputs: bestL, bestP, bestPick[] updated.
void updateBestTanker(int M, int curL, int curP, const int curPick[],
                      int &bestL, int &bestP, int bestPick[]) {
    if (curP > bestP || (curP == bestP && curL < bestL)) {
        bestP = curP;
        bestL = curL;
        for (int i = 0; i < M; i++) bestPick[i] = curPick[i];
    }
}

// Recursive tanker search Version 1: explores both TAKE and SKIP unconditionally.
// Inputs: idx, M, Q, s[], p[], curL, curP, curPick[]. Outputs: best & calls.
void tankerV1(int idx, int M, int Q, const int s[], const int p[],
              int curL, int curP, int curPick[], int &bestL, int &bestP,
              int bestPick[], long long &calls) {
    calls++;
    if (idx == M) {
        if (curL <= Q) updateBestTanker(M, curL, curP, curPick, bestL, bestP, bestPick);
        return;
    }
    curPick[idx] = 1;
    tankerV1(idx + 1, M, Q, s, p, curL + s[idx], curP + p[idx],
             curPick, bestL, bestP, bestPick, calls);
    curPick[idx] = 0;
    tankerV1(idx + 1, M, Q, s, p, curL, curP,
             curPick, bestL, bestP, bestPick, calls);
}

// Recursive tanker search Version 2: skips TAKE branch if request exceeds Q.
// Inputs: idx, M, Q, s[], p[], curL, curP, curPick[]. Outputs: best & calls.
void tankerV2(int idx, int M, int Q, const int s[], const int p[],
              int curL, int curP, int curPick[], int &bestL, int &bestP,
              int bestPick[], long long &calls) {
    calls++;
    if (idx == M) {
        updateBestTanker(M, curL, curP, curPick, bestL, bestP, bestPick);
        return;
    }
    if (curL + s[idx] <= Q) {
        curPick[idx] = 1;
        tankerV2(idx + 1, M, Q, s, p, curL + s[idx], curP + p[idx],
                 curPick, bestL, bestP, bestPick, calls);
    }
    curPick[idx] = 0;
    tankerV2(idx + 1, M, Q, s, p, curL, curP,
             curPick, bestL, bestP, bestPick, calls);
}

// Recursive tanker search Version 3: adds priority upper-bound pruning to V2.
// Inputs: idx, M, Q, s[], p[], sufP[], curL, curP, curPick[]. Outputs: best & calls.
void tankerV3(int idx, int M, int Q, const int s[], const int p[],
              const int sufP[], int curL, int curP, int curPick[],
              int &bestL, int &bestP, int bestPick[], long long &calls) {
    calls++;
    if (curP + sufP[idx] < bestP) return;
    if (idx == M) {
        updateBestTanker(M, curL, curP, curPick, bestL, bestP, bestPick);
        return;
    }
    if (curL + s[idx] <= Q) {
        curPick[idx] = 1;
        tankerV3(idx + 1, M, Q, s, p, sufP, curL + s[idx], curP + p[idx],
                 curPick, bestL, bestP, bestPick, calls);
    }
    curPick[idx] = 0;
    tankerV3(idx + 1, M, Q, s, p, sufP, curL, curP,
             curPick, bestL, bestP, bestPick, calls);
}

// Prints Part 3 requests, best group, version call counts, small test, and P3 sig.
// Inputs: M, requests, best group, calls, sameAll, small test results, sigP3.
void printPart3(int M, const int s[], const int p[], const int bestPick[],
                int bestL, int bestP, const long long calls[], bool sameAll,
                int q4, const int smPick[], int smL, int smP,
                long long smCalls, long long sigP3) {
    cout << "=== PART 3: THE EMERGENCY TANKER ===\n";
    cout << setw(4) << "Req" << "  " << setw(7) << "Litres" << "  "
         << setw(8) << "Priority\n";
    for (int i = 0; i < M; i++) {
        cout << setw(4) << (i + 1) << "  " << setw(7) << s[i] << "  "
             << setw(8) << p[i] << "\n";
    }
    cout << "Best group requests:";
    for (int i = 0; i < M; i++) if (bestPick[i]) cout << " " << (i + 1);
    cout << "\nBest litres = " << bestL << ", Best priority = " << bestP << "\n";
    cout << "Calls: Version 1 = " << calls[0] << ", Version 2 = " << calls[1]
         << ", Version 3 = " << calls[2] << "\n";
    cout << "SAME ANSWER IN ALL VERSIONS: " << (sameAll ? "YES" : "NO") << "\n";
    cout << "Small test (requests 1..4, Q4 = " << q4 << "): best requests =";
    for (int i = 0; i < 4; i++) if (smPick[i]) cout << " " << (i + 1);
    cout << " (" << smL << " litres, priority " << smP
         << "), calls = " << smCalls << "\n";
    cout << "P3 SIGNATURE = " << sigP3 << "\n";
}

// Runs all 3 tanker versions plus small test, prints if show, returns P3 sig.
// Inputs: id and show flag. Output: returns P3 signature.
long long runPart3(int id, bool show) {
    int params[13], s[MAX_M], p[MAX_M], cur[MAX_M], sufP[MAX_M + 1];
    int b1[MAX_M], b2[MAX_M], b3[MAX_M], smPick[MAX_M];
    computeParams(id, params);
    int M = params[3], Q = params[4];
    generateTanker(id, M, s, p);
    sufP[M] = 0;
    for (int i = M - 1; i >= 0; i--) sufP[i] = sufP[i + 1] + p[i];
    for (int i = 0; i < M; i++) cur[i] = b1[i] = b2[i] = b3[i] = smPick[i] = 0;
    int bL1 = 0, bP1 = 0, bL2 = 0, bP2 = 0, bL3 = 0, bP3 = 0, smL = 0, smP = 0;
    long long calls[3] = {0, 0, 0}, smCalls = 0, sig = 0;
    tankerV1(0, M, Q, s, p, 0, 0, cur, bL1, bP1, b1, calls[0]);
    tankerV2(0, M, Q, s, p, 0, 0, cur, bL2, bP2, b2, calls[1]);
    tankerV3(0, M, Q, s, p, sufP, 0, 0, cur, bL3, bP3, b3, calls[2]);
    bool sameAll = (bL1 == bL2 && bP1 == bP2 && bL1 == bL3 && bP1 == bP3);
    for (int i = 0; i < M; i++) {
        if (b1[i] != b2[i] || b1[i] != b3[i]) sameAll = false;
    }
    int q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    tankerV2(0, 4, q4, s, p, 0, 0, cur, smL, smP, smPick, smCalls);
    for (int i = 0; i < M; i++) { addSig(sig, s[i]); addSig(sig, p[i]); }
    for (int i = 0; i < M; i++) if (b1[i]) addSig(sig, i + 1);
    addSig(sig, bP1); addSig(sig, bL1);
    addSig(sig, calls[0]); addSig(sig, calls[1]); addSig(sig, calls[2]);
    addSig(sig, q4);
    for (int i = 0; i < 4; i++) if (smPick[i]) addSig(sig, i + 1);
    addSig(sig, smP); addSig(sig, smL); addSig(sig, smCalls);
    if (show) printPart3(M, s, p, b1, bL1, bP1, calls, sameAll, q4, smPick, smL, smP, smCalls, sig);
    return sig;
}

// ==================== Part 4: Map the Valley ====================

// Fills row/column offsets and arrow symbols for the student's DIR order (0..7).
// Inputs: dirCode (0..7). Outputs: dr[4], dc[4], dArrow[4].
void getDirOffsets(int dirCode, int dr[], int dc[], char dArrow[]) {
    const char orders[8][5] = {
        "NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"
    };
    for (int k = 0; k < 4; k++) {
        char ch = orders[dirCode][k];
        if (ch == 'N')      { dr[k] = -1; dc[k] =  0; dArrow[k] = '^'; }
        else if (ch == 'E') { dr[k] =  0; dc[k] =  1; dArrow[k] = '>'; }
        else if (ch == 'S') { dr[k] =  1; dc[k] =  0; dArrow[k] = 'v'; }
        else                { dr[k] =  0; dc[k] = -1; dArrow[k] = '<'; }
    }
}

// Applies SM smoothing rounds to the height map using a separate temporary grid.
// Inputs: R, C, SM. Input/Output: height grid h[R][C] updated per round.
void smoothHeightMap(int R, int C, int SM, int h[][MAX_C]) {
    int tmp[MAX_R][MAX_C];
    const int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    for (int round = 0; round < SM; round++) {
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                int sum = h[i][j], cnt = 1;
                for (int k = 0; k < 4; k++) {
                    int ni = i + dr[k], nj = j + dc[k];
                    if (ni >= 0 && ni < R && nj >= 0 && nj < C) {
                        sum += h[ni][nj];
                        cnt++;
                    }
                }
                tmp[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) h[i][j] = tmp[i][j];
        }
    }
}

// Builds heights, smoothing, valley shape, wells, rocks, and rain in Part 4 order.
// Inputs: id, R, C, SM, KW, KB. Outputs: h, cellType (0=norm,1=well,2=rock), rain.
void generateValleyMap(int id, int R, int C, int SM, int KW, int KB,
                       int h[][MAX_C], int cellType[][MAX_C], int rain[][MAX_C]) {
    long long st = 0;
    startPart(st, id, 4);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) { h[i][j] = (int)rnd(st, 0, 499); cellType[i][j] = 0; }
    }
    smoothHeightMap(R, C, SM, h);
    int cr = (int)rnd(st, 0, R - 1), cc = (int)rnd(st, 0, C - 1);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    }
    for (int w = 0; w < KW; w++) {
        int r = 0, c = 0;
        do { r = (int)rnd(st, 0, R - 1); c = (int)rnd(st, 0, C - 1); }
        while (cellType[r][c] != 0);
        cellType[r][c] = 1;
    }
    for (int b = 0; b < KB; b++) {
        int r = 0, c = 0;
        do { r = (int)rnd(st, 0, R - 1); c = (int)rnd(st, 0, C - 1); }
        while (cellType[r][c] != 0);
        cellType[r][c] = 2;
    }
    int sr = (int)rnd(st, 0, R - 1), sc = (int)rnd(st, 0, C - 1), P = (int)rnd(st, 60, 120);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int val = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (cellType[i][j] == 2 || val < 0) ? 0 : val;
        }
    }
}

// Determines each cell's downhill flow target and flow display character.
// Inputs: R, C, dirCode, h[][], cellType[][]. Outputs: nextR, nextC, flowMap.
void computeFlowMap(int R, int C, int dirCode, const int h[][MAX_C],
                    const int cellType[][MAX_C], int nextR[][MAX_C],
                    int nextC[][MAX_C], char flowMap[][MAX_C]) {
    int dr[4], dc[4];
    char dArrow[4];
    getDirOffsets(dirCode, dr, dc, dArrow);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            nextR[i][j] = nextC[i][j] = -1;
            if (cellType[i][j] == 2) { flowMap[i][j] = '#'; continue; }
            if (cellType[i][j] == 1) { flowMap[i][j] = 'W'; continue; }
            int bestH = h[i][j], bestK = -1;
            for (int k = 0; k < 4; k++) {
                int ni = i + dr[k], nj = j + dc[k];
                if (ni >= 0 && ni < R && nj >= 0 && nj < C &&
                    cellType[ni][nj] != 2 && h[ni][nj] < bestH) {
                    bestH = h[ni][nj];
                    bestK = k;
                }
            }
            if (bestK == -1) flowMap[i][j] = 'o';
            else {
                nextR[i][j] = i + dr[bestK];
                nextC[i][j] = j + dc[bestK];
                flowMap[i][j] = dArrow[bestK];
            }
        }
    }
}

// Recursively finds the sink for cell (r, c) using memoization arrays.
// Inputs: r, c, nextR, nextC. Outputs: memoR/memoC, sink (sr, sc), calls count.
void findSinkMemo(int r, int c, const int nextR[][MAX_C], const int nextC[][MAX_C],
                  int memoR[][MAX_C], int memoC[][MAX_C],
                  int &sr, int &sc, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) {
        sr = memoR[r][c];
        sc = memoC[r][c];
        return;
    }
    if (nextR[r][c] == -1) {
        sr = r;
        sc = c;
    } else {
        findSinkMemo(nextR[r][c], nextC[r][c], nextR, nextC,
                     memoR, memoC, sr, sc, calls);
    }
    memoR[r][c] = sr;
    memoC[r][c] = sc;
}

// Recursively finds the sink for cell (r, c) without memoization.
// Inputs: r, c, nextR, nextC. Outputs: sink (sr, sc) and calls count.
void findSinkNoMemo(int r, int c, const int nextR[][MAX_C], const int nextC[][MAX_C],
                    int &sr, int &sc, long long &calls) {
    calls++;
    if (nextR[r][c] == -1) {
        sr = r;
        sc = c;
        return;
    }
    findSinkNoMemo(nextR[r][c], nextC[r][c], nextR, nextC, sr, sc, calls);
}

// Sorts basin sinks by height ascending, then row ascending, then col ascending.
// Inputs: numBasins. Input/Outputs: bSinkR, bSinkC, bSinkH, bIsWell sorted.
void sortSinks(int numBasins, int bSinkR[], int bSinkC[],
               int bSinkH[], int bIsWell[]) {
    for (int i = 0; i < numBasins - 1; i++) {
        int best = i;
        for (int j = i + 1; j < numBasins; j++) {
            bool less = (bSinkH[j] < bSinkH[best]) ||
                        (bSinkH[j] == bSinkH[best] && bSinkR[j] < bSinkR[best]) ||
                        (bSinkH[j] == bSinkH[best] && bSinkR[j] == bSinkR[best] &&
                         bSinkC[j] < bSinkC[best]);
            if (less) best = j;
        }
        int tr = bSinkR[i]; bSinkR[i] = bSinkR[best]; bSinkR[best] = tr;
        int tc = bSinkC[i]; bSinkC[i] = bSinkC[best]; bSinkC[best] = tc;
        int th = bSinkH[i]; bSinkH[i] = bSinkH[best]; bSinkH[best] = th;
        int tw = bIsWell[i]; bIsWell[i] = bIsWell[best]; bIsWell[best] = tw;
    }
}

// Computes flow, runs memo & non-memo sink recursion, names basins, sums water.
// Inputs: R, C, dirCode, h, cellType, rain. Outputs: maps, basin table, call counts.
void buildBasins(int R, int C, int dirCode, const int h[][MAX_C],
                 const int cellType[][MAX_C], const int rain[][MAX_C],
                 char flowMap[][MAX_C], char basinMap[][MAX_C], int &numBasins,
                 char bName[], int bSinkR[], int bSinkC[], int bSinkH[],
                 int bIsWell[], int bCells[], long long bWater[],
                 long long &callsMemo, long long &callsNoMemo) {
    int nextR[MAX_R][MAX_C], nextC[MAX_R][MAX_C], memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C];
    int sinkIdx[MAX_R][MAX_C];
    computeFlowMap(R, C, dirCode, h, cellType, nextR, nextC, flowMap);
    numBasins = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            memoR[i][j] = memoC[i][j] = sinkIdx[i][j] = -1;
            if (cellType[i][j] != 2 && nextR[i][j] == -1) {
                bSinkR[numBasins] = i; bSinkC[numBasins] = j;
                bSinkH[numBasins] = h[i][j];
                bIsWell[numBasins] = (cellType[i][j] == 1) ? 1 : 0;
                numBasins++;
            }
        }
    }
    sortSinks(numBasins, bSinkR, bSinkC, bSinkH, bIsWell);
    for (int b = 0; b < numBasins; b++) {
        bName[b] = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
        bCells[b] = 0; bWater[b] = 0;
        sinkIdx[bSinkR[b]][bSinkC[b]] = b;
    }
    callsMemo = callsNoMemo = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (cellType[i][j] == 2) { basinMap[i][j] = '#'; continue; }
            int sr = 0, sc = 0, sr2 = 0, sc2 = 0;
            findSinkMemo(i, j, nextR, nextC, memoR, memoC, sr, sc, callsMemo);
            findSinkNoMemo(i, j, nextR, nextC, sr2, sc2, callsNoMemo);
            int b = sinkIdx[sr][sc];
            basinMap[i][j] = bName[b];
            bCells[b]++;
            bWater[b] += (long long)rain[i][j] * 200LL;
        }
    }
}

// Computes the Part 4 signature from heights, basin letters, basins, and calls.
// Inputs: map dimensions, heights, basinMap, basin table, call counts.
long long computeSigP4(int R, int C, const int h[][MAX_C],
                       const char basinMap[][MAX_C], int numBasins,
                       const int bSinkR[], const int bSinkC[],
                       const int bCells[], const long long bWater[],
                       long long callsMemo, long long callsNoMemo) {
    long long sig = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, h[i][j]);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, (int)basinMap[i][j]);
    for (int b = 0; b < numBasins; b++) {
        addSig(sig, bSinkR[b]); addSig(sig, bSinkC[b]);
        addSig(sig, bCells[b]); addSig(sig, bWater[b]);
    }
    addSig(sig, callsMemo);
    addSig(sig, callsNoMemo);
    return sig;
}

// Prints the height map (optionally), flow map, and basin map.
// Inputs: R, C, h[][], flowMap[][], basinMap[][], showHeights flag.
void printHeightAndFlow(int R, int C, const int h[][MAX_C],
                        const char flowMap[][MAX_C], const char basinMap[][MAX_C],
                        bool showHeights) {
    if (showHeights) {
        cout << "=== PART 4: MAP THE VALLEY ===\nHeight map:\n";
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) cout << setw(4) << h[i][j];
            cout << "\n";
        }
    }
    cout << "Flow map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << flowMap[i][j] << " ";
        cout << "\n";
    }
    cout << "Basin map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << basinMap[i][j] << " ";
        cout << "\n";
    }
}

// Prints the basin table, recursive call counts, and optional P4 signature.
// Inputs: basin arrays, call counts, showSig flag, sigP4.
void printBasinSummary(int numBasins, const char bName[], const int bSinkR[],
                       const int bSinkC[], const int bSinkH[], const int bIsWell[],
                       const int bCells[], const long long bWater[],
                       long long callsMemo, long long callsNoMemo,
                       bool showSig, long long sigP4) {
    cout << "Basin table:\n";
    cout << "Basin  Sink(r,c)  Height  Kind     Cells     Water(L)\n";
    for (int b = 0; b < numBasins; b++) {
        cout << "  " << bName[b] << "    (" << setw(2) << bSinkR[b] << ","
             << setw(2) << bSinkC[b] << ")   " << setw(6) << bSinkH[b] << "  "
             << left << setw(7) << (bIsWell[b] ? "WELL" : "NATURAL") << right
             << "  " << setw(5) << bCells[b] << "  " << setw(11) << bWater[b]
             << "\n";
    }
    cout << "Calls: with memory = " << callsMemo
         << ", without memory = " << callsNoMemo << "\n";
    if (showSig) cout << "P4 SIGNATURE = " << sigP4 << "\n";
}

// Runs Part 4 valley generation and basin analysis, prints if show, returns P4 sig.
// Inputs: id and show flag. Output: returns P4 signature.
long long runPart4(int id, bool show) {
    int params[13], h[MAX_R][MAX_C], cellType[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    char flowMap[MAX_R][MAX_C], basinMap[MAX_R][MAX_C], bName[MAX_BASINS];
    int bSinkR[MAX_BASINS], bSinkC[MAX_BASINS], bSinkH[MAX_BASINS];
    int bIsWell[MAX_BASINS], bCells[MAX_BASINS], numBasins = 0;
    long long bWater[MAX_BASINS], cMemo = 0, cNoMemo = 0;
    computeParams(id, params);
    int R = params[5], C = params[6];
    generateValleyMap(id, R, C, params[7], params[9], params[10], h, cellType, rain);
    buildBasins(R, C, params[8], h, cellType, rain, flowMap, basinMap, numBasins,
                bName, bSinkR, bSinkC, bSinkH, bIsWell, bCells, bWater, cMemo, cNoMemo);
    long long sig = computeSigP4(R, C, h, basinMap, numBasins, bSinkR, bSinkC,
                                 bCells, bWater, cMemo, cNoMemo);
    if (show) {
        printHeightAndFlow(R, C, h, flowMap, basinMap, true);
        printBasinSummary(numBasins, bName, bSinkR, bSinkC, bSinkH, bIsWell,
                          bCells, bWater, cMemo, cNoMemo, true, sig);
    }
    return sig;
}

// ==================== Part 5: Connect the Reservoirs ====================

// Builds the reservoir adjacency matrix A and sorted pipe list using Part 5 RNG.
// Inputs: id, NR. Outputs: A[][], numPipes, pipeU[], pipeV[].
void generatePipes(int id, int NR, int A[][MAX_NR], int &numPipes,
                   int pipeU[], int pipeV[]) {
    long long st = 0;
    startPart(st, id, 5);
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) A[i][j] = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (rnd(st, 1, 100) <= 40) A[u][v] = A[v][u] = 1;
        }
    }
    for (int v = 1; v < NR; v++) {
        bool hasPrev = false;
        for (int u = 0; u < v; u++) if (A[u][v] == 1) hasPrev = true;
        if (!hasPrev) A[v - 1][v] = A[v][v - 1] = 1;
    }
    numPipes = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (A[u][v] == 1) { pipeU[numPipes] = u; pipeV[numPipes++] = v; }
        }
    }
}

// Multiplies two NR x NR matrices X and Y into Z, applying modulo if modVal > 0.
// Inputs: NR, X, Y, modVal. Output: product matrix Z.
void matMulMod(int NR, const long long X[][MAX_NR], const long long Y[][MAX_NR],
               long long Z[][MAX_NR], long long modVal) {
    long long tmp[MAX_NR][MAX_NR];
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            long long sum = 0;
            for (int t = 0; t < NR; t++) {
                long long prod = X[i][t] * Y[t][j];
                if (modVal > 0) sum = (sum + (prod % modVal)) % modVal;
                else sum += prod;
            }
            tmp[i][j] = sum;
        }
    }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) Z[i][j] = tmp[i][j];
}

// Recursively computes A^k mod WALK_MOD by repeated squaring and counts mults.
// Inputs: NR, matrix A, exponent k. Outputs: res = A^k mod WALK_MOD, mults count.
void powerMatrixRec(int NR, const long long A[][MAX_NR], int k,
                    long long res[][MAX_NR], int &mults) {
    if (k == 1) {
        for (int i = 0; i < NR; i++) {
            for (int j = 0; j < NR; j++) res[i][j] = A[i][j] % WALK_MOD;
        }
        return;
    }
    long long H[MAX_NR][MAX_NR];
    powerMatrixRec(NR, A, k / 2, H, mults);
    matMulMod(NR, H, H, res, WALK_MOD);
    mults++;
    if (k % 2 == 1) {
        matMulMod(NR, res, A, res, WALK_MOD);
        mults++;
    }
}

// Recursively computes determinant of an s x s matrix expanding row 0 completely.
// Inputs: size s, matrix m. Outputs: returns determinant and increments calls.
long long detRec(int s, const long long m[][MAX_NR], long long &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sign = 1, sub[MAX_NR][MAX_NR];
    for (int col = 0; col < s; col++) {
        for (int i = 1; i < s; i++) {
            int sc = 0;
            for (int j = 0; j < s; j++) {
                if (j != col) sub[i - 1][sc++] = m[i][j];
            }
        }
        total += sign * m[0][col] * detRec(s - 1, sub, calls);
        sign = -sign;
    }
    return total;
}

// Recursively visits all reservoirs reachable from u in adjacency matrix adj.
// Inputs: current node u, NR, adj[][]. Input/Output: vis[] marked with 1s.
void visitResRec(int u, int NR, const int adj[][MAX_NR], int vis[]) {
    vis[u] = 1;
    for (int v = 0; v < NR; v++) {
        if (adj[u][v] == 1 && !vis[v]) visitResRec(v, NR, adj, vis);
    }
}

// Recursively enumerates all combinations of NR-1 pipes and tests connectivity.
// Inputs: idx, picked, NR, numPipes, pipeU/V, adj. Outputs: groups, plans counts.
void countPlansRec(int idx, int picked, int NR, int numPipes,
                   const int pipeU[], const int pipeV[], int adj[][MAX_NR],
                   long long &groups, long long &plans) {
    if (picked == NR - 1) {
        groups++;
        int vis[MAX_NR];
        for (int i = 0; i < NR; i++) vis[i] = 0;
        visitResRec(0, NR, adj, vis);
        bool allVis = true;
        for (int i = 0; i < NR; i++) if (!vis[i]) allVis = false;
        if (allVis) plans++;
        return;
    }
    if (idx == numPipes || picked + (numPipes - idx) < NR - 1) return;
    int u = pipeU[idx], v = pipeV[idx];
    adj[u][v] = adj[v][u] = 1;
    countPlansRec(idx + 1, picked + 1, NR, numPipes, pipeU, pipeV, adj, groups, plans);
    adj[u][v] = adj[v][u] = 0;
    countPlansRec(idx + 1, picked, NR, numPipes, pipeU, pipeV, adj, groups, plans);
}

// Builds the Laplacian minor and computes spanning-tree pipe plans via Kirchhoff.
// Inputs: NR, adjacency matrix A[][]. Outputs: returns plans and sets detCalls.
long long computeKirchhoffPlans(int NR, const int A[][MAX_NR], long long &detCalls) {
    detCalls = 0;
    if (NR <= 1) return 1;
    long long L[MAX_NR][MAX_NR];
    for (int i = 0; i < NR - 1; i++) {
        int deg = 0;
        for (int j = 0; j < NR; j++) deg += A[i][j];
        for (int j = 0; j < NR - 1; j++) {
            L[i][j] = (i == j) ? deg : ((A[i][j] == 1) ? -1 : 0);
        }
    }
    return detRec(NR - 1, L, detCalls);
}

// Prints Part 5 pipe list, matrix A, diagonal of A^2, W, mults, plans, and P5 sig.
// Inputs: all Part 5 results and sigP5. Output: formatted Part 5 output to cout.
void printPart5(int NR, int numPipes, const int pipeU[], const int pipeV[],
                const int A[][MAX_NR], const long long a2Diag[],
                const long long W[][MAX_NR], int mults1, int mults2,
                long long plansDet, long long detCalls, long long groupsChecked,
                long long plansGroup, long long sigP5) {
    cout << "=== PART 5: CONNECT THE RESERVOIRS ===\nPipes (" << numPipes << "):";
    for (int i = 0; i < numPipes; i++) {
        cout << " " << (char)('A' + pipeU[i]) << (char)('A' + pipeV[i]);
    }
    cout << "\nMatrix A:\n";
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << A[i][j] << " ";
        cout << "\n";
    }
    cout << "Diagonal of A^2 (and pipe count at each reservoir):\n";
    for (int i = 0; i < NR; i++) {
        int deg = 0;
        for (int j = 0; j < NR; j++) deg += A[i][j];
        cout << "  " << (char)('A' + i) << ": A^2=" << a2Diag[i]
             << ", pipes=" << deg << "\n";
    }
    cout << "Matrix W = A^K mod " << WALK_MOD << ":\n";
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) cout << setw(8) << W[i][j];
        cout << "\n";
    }
    cout << "Multiplications: Method 1 = " << mults1 << ", Method 2 = " << mults2 << "\n";
    cout << "Pipe plans: Kirchhoff = " << plansDet << " (det calls = " << detCalls
         << "), Groups = " << plansGroup << " (checked = " << groupsChecked << ")\n";
    cout << "P5 SIGNATURE = " << sigP5 << "\n";
}

// Runs Part 5 pipe network, walks, spanning-tree plans, prints if show, returns P5.
// Inputs: id and show flag. Output: returns P5 signature.
long long runPart5(int id, bool show) {
    int params[13], A[MAX_NR][MAX_NR], adj[MAX_NR][MAX_NR];
    int pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0, m1 = 0, m2 = 0;
    long long All[MAX_NR][MAX_NR], A2[MAX_NR][MAX_NR], W1[MAX_NR][MAX_NR], W2[MAX_NR][MAX_NR];
    long long a2Diag[MAX_NR], detCalls = 0, groups = 0, plansG = 0, sig = 0;
    computeParams(id, params);
    int NR = params[11], K = params[12];
    generatePipes(id, NR, A, numPipes, pipeU, pipeV);
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) { All[i][j] = W1[i][j] = A[i][j]; adj[i][j] = 0; }
    }
    matMulMod(NR, All, All, A2, 0);
    for (int i = 0; i < NR; i++) a2Diag[i] = A2[i][i];
    for (int t = 1; t < K; t++) { matMulMod(NR, W1, All, W1, WALK_MOD); m1++; }
    powerMatrixRec(NR, All, K, W2, m2);
    long long plansD = computeKirchhoffPlans(NR, A, detCalls);
    countPlansRec(0, 0, NR, numPipes, pipeU, pipeV, adj, groups, plansG);
    addSig(sig, NR); addSig(sig, numPipes);
    for (int i = 0; i < numPipes; i++) { addSig(sig, pipeU[i]); addSig(sig, pipeV[i]); }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) addSig(sig, W2[i][j]);
    addSig(sig, m1); addSig(sig, m2);
    addSig(sig, plansD); addSig(sig, detCalls);
    addSig(sig, groups); addSig(sig, plansG);
    if (show) {
        printPart5(NR, numPipes, pipeU, pipeV, A, a2Diag, W2, m1, m2,
                   plansD, detCalls, groups, plansG, sig);
    }
    return sig;
}

// ==================== Part 6: Control Room, SMS & Supply ====================

// Appends the decimal representation of a positive integer to a char buffer.
// Inputs: num (> 0). Input/Outputs: buf[] and current index pos updated.
void appendDigits(char buf[], int &pos, int num) {
    char rev[12];
    int n = 0;
    while (num > 0) { rev[n++] = (char)('0' + (num % 10)); num /= 10; }
    for (int i = n - 1; i >= 0; i--) buf[pos++] = rev[i];
}

// Encodes the basin map into the KAREZ SMS RLE report and computes length/hash.
// Inputs: R, C, id, basinMap. Outputs: report, repLen, smsNeeded, repHash.
void encodeRLE(int R, int C, int id, const char basinMap[][MAX_C], char report[],
               int &repLen, int &smsNeeded, long long &repHash) {
    int pos = 0, div = 100000;
    const char prefix[6] = "KAREZ";
    for (int i = 0; i < 5; i++) report[pos++] = prefix[i];
    for (int d = 0; d < 6; d++) {
        report[pos++] = (char)('0' + (id / div) % 10);
        div /= 10;
    }
    report[pos++] = ':';
    for (int i = 0; i < R; i++) {
        if (i > 0) report[pos++] = '/';
        int j = 0;
        while (j < C) {
            char ch = basinMap[i][j];
            int run = 1;
            while (j + run < C && basinMap[i][j + run] == ch) run++;
            if (run > 1) appendDigits(report, pos, run);
            report[pos++] = ch;
            j += run;
        }
    }
    report[pos] = '\0';
    repLen = pos;
    smsNeeded = (repLen + 159) / 160;
    repHash = 0;
    for (int i = 0; i < repLen; i++) {
        repHash = (repHash * 131LL + (int)report[i]) % SIG_MOD;
    }
}

// Decodes the KAREZ SMS report back to a 2-D grid and verifies exact equality.
// Inputs: R, C, report[], original basinMap[][]. Output: true if round trip OK.
bool decodeAndVerifyRLE(int R, int C, const char report[],
                        const char basinMap[][MAX_C]) {
    int p = 0;
    while (report[p] != '\0' && report[p] != ':') p++;
    if (report[p] != ':') return false;
    p++;
    char dec[MAX_R][MAX_C];
    int r = 0, c = 0;
    while (report[p] != '\0') {
        if (report[p] == '/') {
            if (c != C || r + 1 >= R) return false;
            r++; c = 0; p++;
            continue;
        }
        int run = 0;
        while (report[p] >= '0' && report[p] <= '9') {
            run = run * 10 + (report[p] - '0'); p++;
        }
        if (run == 0) run = 1;
        if (report[p] == '\0' || report[p] == '/') return false;
        char ch = report[p++];
        for (int k = 0; k < run; k++) {
            if (c >= C) return false;
            dec[r][c++] = ch;
        }
    }
    if (r != R - 1 || c != C) return false;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) if (dec[i][j] != basinMap[i][j]) return false;
    }
    return true;
}

// Distributes each basin's rain water to the mohallas located inside it.
// Inputs: N, R, C, mohalla locations/demands, basinMap, basin names & waters.
// Outputs: mBasin[], mRecv[], totDeliv, cutOffCnt, waterLeft.
void computeBasinSupply(int N, int R, int C, const int mLR[], const int mLC[],
                        const long long mDem[], const char basinMap[][MAX_C],
                        int numBasins, const char bName[],
                        const long long bWater[], char mBasin[],
                        long long mRecv[], long long &totDeliv,
                        int &cutOffCnt, long long &waterLeft) {
    cutOffCnt = 0;
    for (int i = 0; i < N; i++) {
        mBasin[i] = basinMap[(mLR[i] * R) / 100][(mLC[i] * C) / 100];
        mRecv[i] = 0;
        if (mBasin[i] == '#') cutOffCnt++;
    }
    totDeliv = waterLeft = 0;
    for (int b = 0; b < numBasins; b++) {
        int idxs[MAX_N], cnt = 0;
        long long sumD = 0;
        for (int i = 0; i < N; i++) {
            if (mBasin[i] == bName[b]) { idxs[cnt++] = i; sumD += mDem[i]; }
        }
        if (cnt == 0) {
            waterLeft += bWater[b];
        } else if (sumD <= bWater[b]) {
            for (int k = 0; k < cnt; k++) mRecv[idxs[k]] = mDem[idxs[k]];
            totDeliv += sumD;
            waterLeft += (bWater[b] - sumD);
        } else {
            applyLargestRemainder(cnt, bWater[b], idxs, mDem, mRecv);
            totDeliv += bWater[b];
        }
    }
}

// Computes the Part 6 signature from SMS stats and basin supply results.
// Inputs: N, SMS stats, mBasin[], mRecv[], totDeliv, waterLeft. Output: P6 sig.
long long computeSigP6(int N, int repLen, int smsNeeded, long long repHash,
                       const char mBasin[], const long long mRecv[],
                       long long totDeliv, long long waterLeft) {
    long long sig = 0;
    addSig(sig, repLen);
    addSig(sig, smsNeeded);
    addSig(sig, repHash);
    for (int i = 0; i < N; i++) {
        addSig(sig, (int)mBasin[i]);
        addSig(sig, mRecv[i]);
    }
    addSig(sig, totDeliv);
    addSig(sig, waterLeft);
    return sig;
}

// Prints Part 6 SMS report details, basin supply table, totals, and P6 sig.
// Inputs: N, mohalla data, SMS report stats, supply results, sigP6.
void printPart6(int N, const char mCode[][7], const long long mDem[],
                const char report[], int repLen, int smsNeeded, long long repHash,
                bool roundTripOk, const char mBasin[], const long long mRecv[],
                long long totDeliv, int cutOffCnt, long long waterLeft,
                long long sigP6) {
    cout << "=== PART 6: SMS REPORT AND BASIN SUPPLY ===\n";
    cout << "SMS Report: " << report << "\n";
    cout << "Length = " << repLen << ", SMS needed = " << smsNeeded
         << ", Hash = " << repHash << "\n";
    cout << "ROUND TRIP: " << (roundTripOk ? "OK" : "FAILED") << "\n";
    cout << setw(3) << "#" << "  " << setw(6) << "Code" << "  "
         << setw(7) << "Basin" << "  " << setw(10) << "Demand" << "  "
         << setw(10) << "Received" << "  " << setw(4) << "Pct\n";
    for (int i = 0; i < N; i++) {
        long long pct = (mRecv[i] * 100LL) / mDem[i];
        cout << setw(3) << (i + 1) << "  " << setw(6) << mCode[i] << "  ";
        if (mBasin[i] == '#') cout << setw(7) << "CUT OFF";
        else cout << setw(7) << mBasin[i];
        cout << "  " << setw(10) << mDem[i] << "  " << setw(10) << mRecv[i]
             << "  " << setw(3) << pct << "%\n";
    }
    cout << "Totals: delivered = " << totDeliv << " litres, cut off = "
         << cutOffCnt << ", water left = " << waterLeft << " litres\n";
    cout << "P6 SIGNATURE = " << sigP6 << "\n";
}

// Runs Part 6 SMS report and basin supply, prints if show, returns P6 signature.
// Inputs: id and show flag. Output: returns P6 signature.
long long runPart6(int id, bool show) {
    int params[13], mSize[MAX_N], mLR[MAX_N], mLC[MAX_N];
    int h[MAX_R][MAX_C], cellType[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    int bSinkR[MAX_BASINS], bSinkC[MAX_BASINS], bSinkH[MAX_BASINS];
    int bIsWell[MAX_BASINS], bCells[MAX_BASINS], numBasins = 0;
    int repLen = 0, smsNeeded = 0, cutOffCnt = 0;
    char mType[MAX_N], mCode[MAX_N][7], mBasin[MAX_N], bName[MAX_BASINS];
    char flowMap[MAX_R][MAX_C], basinMap[MAX_R][MAX_C], report[MAX_REPORT];
    long long mDem[MAX_N], mRecv[MAX_N], bWater[MAX_BASINS];
    long long totalD = 0, cMemo = 0, cNoMemo = 0, repHash = 0, totDeliv = 0, wLeft = 0;
    computeParams(id, params);
    int N = params[0], R = params[5], C = params[6];
    generateMohallas(id, N, mType, mSize, mCode, mLR, mLC, mDem, totalD);
    generateValleyMap(id, R, C, params[7], params[9], params[10], h, cellType, rain);
    buildBasins(R, C, params[8], h, cellType, rain, flowMap, basinMap, numBasins,
                bName, bSinkR, bSinkC, bSinkH, bIsWell, bCells, bWater, cMemo, cNoMemo);
    encodeRLE(R, C, id, basinMap, report, repLen, smsNeeded, repHash);
    bool rtOk = decodeAndVerifyRLE(R, C, report, basinMap);
    computeBasinSupply(N, R, C, mLR, mLC, mDem, basinMap, numBasins, bName, bWater,
                       mBasin, mRecv, totDeliv, cutOffCnt, wLeft);
    long long sig = computeSigP6(N, repLen, smsNeeded, repHash, mBasin, mRecv, totDeliv, wLeft);
    if (show) {
        printPart6(N, mCode, mDem, report, repLen, smsNeeded, repHash, rtOk,
                   mBasin, mRecv, totDeliv, cutOffCnt, wLeft, sig);
    }
    return sig;
}

// Searches for a mohalla by code (case-insensitive) via binary search on sorted codes.
// Inputs: active ID and query string. Output: prints match details or NOT FOUND.
void runFindCommand(int id, const char query[]) {
    int params[13], mSize[MAX_N], mLR[MAX_N], mLC[MAX_N], order[MAX_N];
    char mType[MAX_N], mCode[MAX_N][7], key[MAX_LINE];
    long long mDem[MAX_N], totalD = 0;
    computeParams(id, params);
    int N = params[0];
    generateMohallas(id, N, mType, mSize, mCode, mLR, mLC, mDem, totalD);
    strCopy(key, query);
    strToUpper(key);
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            if (strCmp(mCode[order[j]], mCode[order[best]]) < 0) best = j;
        }
        int tmp = order[i]; order[i] = order[best]; order[best] = tmp;
    }
    int lo = 0, hi = N - 1, cmps = 0, found = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        cmps++;
        int c = strCmp(mCode[order[mid]], key);
        if (c == 0) { found = order[mid]; break; }
        else if (c < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    if (found != -1) {
        cout << "FOUND: Mohalla " << (found + 1) << " (" << mCode[found]
             << "), type " << mType[found] << ", size " << mSize[found]
             << ", demand " << mDem[found] << ", location (" << mLR[found]
             << ", " << mLC[found] << ") in " << cmps << " comparisons.\n";
    } else {
        cout << "NOT FOUND: " << key << " (" << cmps << " comparisons).\n";
    }
}

// Reads a custom r x c height map from cin and prints its flow and basin analysis.
// Inputs: student's dirCode, rows r, cols c. Output: flow/basin maps and table.
void handleTestMap(int dirCode, int r, int c) {
    if (r < 1 || r > MAX_R || c < 1 || c > MAX_C) {
        cout << "ERROR: bad number\n"; return;
    }
    int h[MAX_R][MAX_C], cellType[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    char line[MAX_LINE], words[MAX_WORDS][MAX_LINE];
    for (int i = 0; i < r; i++) {
        if (!cin.getline(line, MAX_LINE)) return;
        cout << ">> " << line << "\n";
        int wc = splitWords(line, words, MAX_WORDS);
        if (wc < c) { cout << "ERROR: missing value\n"; return; }
        for (int j = 0; j < c; j++) {
            if (!textToSignedInt(words[j], h[i][j])) {
                cout << "ERROR: bad number\n"; return;
            }
            cellType[i][j] = rain[i][j] = 0;
        }
    }
    char flowMap[MAX_R][MAX_C], basinMap[MAX_R][MAX_C], bName[MAX_BASINS];
    int bSinkR[MAX_BASINS], bSinkC[MAX_BASINS], bSinkH[MAX_BASINS];
    int bIsWell[MAX_BASINS], bCells[MAX_BASINS], numBasins = 0;
    long long bWater[MAX_BASINS], cMemo = 0, cNoMemo = 0;
    buildBasins(r, c, dirCode, h, cellType, rain, flowMap, basinMap, numBasins,
                bName, bSinkR, bSinkC, bSinkH, bIsWell, bCells, bWater, cMemo, cNoMemo);
    printHeightAndFlow(r, c, h, flowMap, basinMap, false);
    printBasinSummary(numBasins, bName, bSinkR, bSinkC, bSinkH, bIsWell,
                      bCells, bWater, cMemo, cNoMemo, false, 0);
}

// Reads a custom network of n reservoirs and m pipes and counts pipe plans.
// Inputs: reservoir count n, pipe count m. Output: both methods' plan counts.
void handleTestPipes(int n, int m) {
    if (n < 1 || n > MAX_NR || m < 0 || m > MAX_PIPES) {
        cout << "ERROR: bad number\n"; return;
    }
    int A[MAX_NR][MAX_NR], adj[MAX_NR][MAX_NR];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) A[i][j] = adj[i][j] = 0;
    char line[MAX_LINE], words[MAX_WORDS][MAX_LINE];
    for (int i = 0; i < m; i++) {
        if (!cin.getline(line, MAX_LINE)) return;
        cout << ">> " << line << "\n";
        int wc = splitWords(line, words, MAX_WORDS);
        if (wc < 2) { cout << "ERROR: missing value\n"; return; }
        strToUpper(words[0]); strToUpper(words[1]);
        int u = words[0][0] - 'A', v = words[1][0] - 'A';
        if (u >= 0 && u < n && v >= 0 && v < n && u != v) A[u][v] = A[v][u] = 1;
    }
    int pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0;
    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            if (A[u][v] == 1) { pipeU[numPipes] = u; pipeV[numPipes++] = v; }
        }
    }
    long long detCalls = 0, groups = 0, plansG = 0;
    long long plansD = computeKirchhoffPlans(n, A, detCalls);
    countPlansRec(0, 0, n, numPipes, pipeU, pipeV, adj, groups, plansG);
    cout << "TESTPIPES (" << n << " reservoirs, " << numPipes << " pipes): "
         << "Kirchhoff = " << plansD << " (det calls = " << detCalls
         << "), Groups = " << plansG << " (checked = " << groups << ")\n";
}

// Runs Parts 0 to 6 (printing parts if showParts) and prints P0..P6 and FINAL.
// Inputs: id and showParts flag. Output: prints signatures to cout.
void runAllOrSign(int id, bool showParts) {
    long long sig[7], finalSig = 0;
    sig[0] = runPart0(id, showParts);
    sig[1] = runPart1(id, showParts);
    sig[2] = runPart2(id, showParts);
    sig[3] = runPart3(id, showParts);
    sig[4] = runPart4(id, showParts);
    sig[5] = runPart5(id, showParts);
    sig[6] = runPart6(id, showParts);
    for (int i = 0; i < 7; i++) {
        cout << "P" << i << " SIGNATURE = " << sig[i] << "\n";
        addSig(finalSig, sig[i]);
    }
    cout << "FINAL = " << finalSig << "\n";
}

// Maps an uppercase command keyword to an integer code for the control switch.
// Inputs: uppercase C-string word. Output: command ID (1..15) or 0 if unknown.
int getCommandCode(const char word[]) {
    const char cmds[15][10] = {
        "ID", "PARAMS", "PEOPLE", "SHARE", "TANKER",
        "MAP", "PIPES", "REPORT", "FIND", "TESTMAP",
        "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"
    };
    for (int i = 0; i < 15; i++) {
        if (strCmp(word, cmds[i]) == 0) return i + 1;
    }
    return 0;
}

// Prints the list of supported KAREZ-26 control room commands.
// Inputs: none. Output: command help summary to cout.
void printHelp() {
    cout << "Commands: ID n | PARAMS | PEOPLE | SHARE | TANKER | MAP | PIPES | "
         << "REPORT | FIND code | TESTMAP r c | TESTPIPES n m | ALL | SIGN | "
         << "HELP | QUIT\n";
}

// Dispatches a single control room command using a switch statement.
// Inputs: cmd code, words[], wc. Input/Outputs: hasID, id; returns false on QUIT.
bool executeCommand(int cmd, char words[][MAX_LINE], int wc, bool &hasID, int &id) {
    if (cmd == 0)  { cout << "ERROR: unknown command\n"; return true; }
    if (cmd == 14) { printHelp(); return true; }
    if (cmd == 15) return false;
    if (cmd != 1 && !hasID) { cout << "ERROR: give ID first\n"; return true; }
    int a1 = 0, a2 = 0;
    switch (cmd) {
        case 1:
            if (wc < 2) { cout << "ERROR: missing value\n"; break; }
            if (!textToInt(words[1], a1)) { cout << "ERROR: bad number\n"; break; }
            if (a1 > 999999) { cout << "ERROR: ID must be from 0 to 999999\n"; break; }
            id = a1; hasID = true; runPart0(id, true); break;
        case 2: runPart0(id, true); break;
        case 3: runPart1(id, true); break;
        case 4: runPart2(id, true); break;
        case 5: runPart3(id, true); break;
        case 6: runPart4(id, true); break;
        case 7: runPart5(id, true); break;
        case 8: runPart6(id, true); break;
        case 9:
            if (wc < 2) { cout << "ERROR: missing value\n"; break; }
            runFindCommand(id, words[1]); break;
        case 10:
            if (wc < 3) { cout << "ERROR: missing value\n"; break; }
            if (!textToInt(words[1], a1) || !textToInt(words[2], a2)) {
                cout << "ERROR: bad number\n"; break;
            }
            handleTestMap(id % 8, a1, a2); break;
        case 11:
            if (wc < 3) { cout << "ERROR: missing value\n"; break; }
            if (!textToInt(words[1], a1) || !textToInt(words[2], a2)) {
                cout << "ERROR: bad number\n"; break;
            }
            handleTestPipes(a1, a2); break;
        case 12: runAllOrSign(id, true); break;
        case 13: runAllOrSign(id, false); break;
    }
    return true;
}

// Runs the interactive KAREZ-26 control room command loop until QUIT or EOF.
// Inputs: commands from cin. Outputs: echoed commands and outputs to cout.
void runControlRoom() {
    bool hasID = false;
    int id = 0;
    char line[MAX_LINE], words[MAX_WORDS][MAX_LINE];
    while (cin.getline(line, MAX_LINE)) {
        cout << ">> " << line << "\n";
        int wc = splitWords(line, words, MAX_WORDS);
        if (wc == 0) continue;
        strToUpper(words[0]);
        int cmd = getCommandCode(words[0]);
        if (!executeCommand(cmd, words, wc, hasID, id)) break;
    }
}

// Entry point: prints the required student header line and starts control room.
// Inputs: none. Output: returns 0 upon normal program termination.
int main() {
    cout << "KAREZ-26 by Muhammad Bilal, CMS ID 600757\n";
    runControlRoom();
    return 0;
}
