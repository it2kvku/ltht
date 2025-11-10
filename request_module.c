#include "bankers.h"

void apply_request_temp(SystemState *S, int pid, const int request[]) {
    for (int j = 0; j < S->m; j++) {
        S->Available[j] -= request[j];
        S->Allocation[pid][j] += request[j];
        S->Need[pid][j] -= request[j];
    }
}

void rollback_request_temp(SystemState *S, int pid, const int request[]) {
    for (int j = 0; j < S->m; j++) {
        S->Available[j] += request[j];
        S->Allocation[pid][j] -= request[j];
        S->Need[pid][j] += request[j];
    }
}

void handle_request(SystemState *S, int pid, const int request[]) {
    if (!leq_vector(request, S->Need[pid], S->m)) {
        printf("Request exceeds Need.\n");
        return;
    }
    if (!leq_vector(request, S->Available, S->m)) {
        printf("Not enough Available resources.\n");
        return;
    }
    apply_request_temp(S, pid, request);
    int seq[MAXN];
    if (is_safe_state(S, seq)) {
        printf("Request GRANTED. Safe sequence: ");
        for (int i = 0; i < S->n; i++) {
            printf("P%d", seq[i]);
            if (i < S->n - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        rollback_request_temp(S, pid, request);
        printf("Request DENIED (unsafe state).\n");
    }
}

