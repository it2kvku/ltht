#include "bankers.h"

void compute_need(SystemState *S) {
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            S->Need[i][j] = S->Max[i][j] - S->Allocation[i][j];
}

bool leq_vector(const int a[], const int b[], int m) {
    for (int j = 0; j < m; j++)
        if (a[j] > b[j]) return false;
    return true;
}

bool is_safe_state(const SystemState *S, int safeSeq[]) {
    int Work[MAXM];
    bool Finish[MAXN];
    for (int j = 0; j < S->m; j++) Work[j] = S->Available[j];
    for (int i = 0; i < S->n; i++) Finish[i] = false;

    int count = 0;
    while (count < S->n) {
        bool found = false;
        for (int i = 0; i < S->n; i++) {
            if (!Finish[i] && leq_vector(S->Need[i], Work, S->m)) {
                for (int j = 0; j < S->m; j++)
                    Work[j] += S->Allocation[i][j];
                Finish[i] = true;
                safeSeq[count++] = i;
                found = true;
            }
        }
        if (!found) break;
    }
    for (int i = 0; i < S->n; i++)
        if (!Finish[i]) return false;
    return true;
}

