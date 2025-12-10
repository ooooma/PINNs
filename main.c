#include <stdio.h>
#include <string.h>

#define MAXN 200005
#define INF 1000000000

static int bitcount(int mask) {
    if (mask == 3) return 2;
    return mask ? 1 : 0;
}

int main(void) {
    static char row[2][MAXN];
    if (scanf("%s", row[0]) != 1) {
        return 0;
    }
    if (scanf("%s", row[1]) != 1) {
        return 0;
    }

    int n = (int)strlen(row[0]);
    int total_init = 0;
    for (int r = 0; r < 2; ++r) {
        for (int i = 0; i < n; ++i) {
            if (row[r][i] == '#') {
                total_init++;
            }
        }
    }

    if (total_init == 0) {
        printf("0\n");
        return 0;
    }

    int first = -1, last = -1;
    for (int i = 0; i < n; ++i) {
        if (row[0][i] == '#' || row[1][i] == '#') {
            if (first == -1) {
                first = i;
            }
            last = i;
        }
    }

    static int need[MAXN];
    int len = 0;
    for (int col = first; col <= last; ++col) {
        int mask = 0;
        if (row[0][col] == '#') mask |= 1;
        if (row[1][col] == '#') mask |= 2;
        need[len++] = mask;
    }

    int dp_prev[4], dp_curr[4];
    for (int i = 0; i < 4; ++i) {
        dp_prev[i] = dp_curr[i] = INF;
    }

    // dp_idx keeps minimal sensors used when column idx ends with mask pattern.
    for (int idx = 0; idx < len; ++idx) {
        for (int i = 0; i < 4; ++i) {
            dp_curr[i] = INF;
        }
        for (int mask = 1; mask <= 3; ++mask) {
            if ((mask & need[idx]) != need[idx]) continue;
            int cost = bitcount(mask);
            if (idx == 0) {
                if (dp_curr[mask] > cost) {
                    dp_curr[mask] = cost;
                }
            } else {
                for (int prev = 1; prev <= 3; ++prev) {
                    if (dp_prev[prev] >= INF) continue;
                    if ((prev & mask) == 0) continue; // ensure connection
                    int val = dp_prev[prev] + cost;
                    if (val < dp_curr[mask]) {
                        dp_curr[mask] = val;
                    }
                }
            }
        }
        for (int i = 0; i < 4; ++i) {
            dp_prev[i] = dp_curr[i];
        }
    }

    int min_total = INF;
    for (int mask = 1; mask <= 3; ++mask) {
        if (dp_prev[mask] < min_total) {
            min_total = dp_prev[mask];
        }
    }

    int answer = min_total - total_init;
    if (answer < 0) answer = 0;
    printf("%d\n", answer);
    return 0;
}

