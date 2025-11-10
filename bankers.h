#ifndef BANKERS_H
#define BANKERS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdarg.h>

#define MAXN 50
#define MAXM 50

typedef struct {
    int n; // processes
    int m; // resource types
    int Allocation[MAXN][MAXM];
    int Max[MAXN][MAXM];
    int Need[MAXN][MAXM];
    int Available[MAXM];
} SystemState;

void print_vector(const char *title, const int a[], int m);
void print_matrix(const char *title, const int a[][MAXM], int n, int m);
void print_state(const SystemState *S);

int read_input_from_stdin(SystemState *S);
int read_input_from_file(SystemState *S, const char *filepath);
int validate_input(const SystemState *S);

void compute_need(SystemState *S);
bool leq_vector(const int a[], const int b[], int m);
bool is_safe_state(const SystemState *S, int safeSeq[]);

void apply_request_temp(SystemState *S, int pid, const int request[]);
void rollback_request_temp(SystemState *S, int pid, const int request[]);
void handle_request(SystemState *S, int pid, const int request[]);

void run_menu(SystemState *S);

#endif

