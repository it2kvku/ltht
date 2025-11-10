#include "bankers.h"

void print_vector(const char *title, const int a[], int m) {
    printf("%s: [", title);
    for (int j = 0; j < m; ++j) {
        printf("%d", a[j]);
        if (j + 1 < m) printf(" ");
    }
    printf("]\n");
}

void print_matrix(const char *title, const int a[][MAXM], int n, int m) {
    printf("%s:\n", title);
    for (int i = 0; i < n; ++i) {
        printf("P%-2d |", i);
        for (int j = 0; j < m; ++j) {
            printf(" %d", a[i][j]);
        }
        printf("\n");
    }
}

void print_state(const SystemState *S) {
    printf("\n=== CURRENT STATE ===\n");
    print_matrix("Allocation", S->Allocation, S->n, S->m);
    print_matrix("Max       ", S->Max, S->n, S->m);
    print_matrix("Need      ", S->Need, S->n, S->m);
    print_vector("Available ", S->Available, S->m);
}

int read_input_from_stdin(SystemState *S) {
    printf("Enter number of processes n: ");
    scanf("%d", &S->n);
    printf("Enter number of resource types m: ");
    scanf("%d", &S->m);

    printf("\n-- Allocation matrix --\n");
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            scanf("%d", &S->Allocation[i][j]);

    printf("\n-- Max matrix --\n");
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            scanf("%d", &S->Max[i][j]);

    printf("\n-- Available vector --\n");
    for (int j = 0; j < S->m; j++)
        scanf("%d", &S->Available[j]);

    return 0;
}

int read_input_from_file(SystemState *S, const char *filepath) {
    FILE *f = fopen(filepath, "r");
    if (!f) return -1;
    fscanf(f, "%d %d", &S->n, &S->m);
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            fscanf(f, "%d", &S->Allocation[i][j]);
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            fscanf(f, "%d", &S->Max[i][j]);
    for (int j = 0; j < S->m; j++)
        fscanf(f, "%d", &S->Available[j]);
    fclose(f);
    return 0;
}

int validate_input(const SystemState *S) {
    for (int i = 0; i < S->n; i++)
        for (int j = 0; j < S->m; j++)
            if (S->Max[i][j] < S->Allocation[i][j]) return -1;
    return 0;
}

