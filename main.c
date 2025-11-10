#include "bankers.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

FILE *logFile = NULL;

// ✅ Hàm in ra màn hình và ghi vào file đồng thời (đã sửa lỗi va_list)
void log_print(const char *format, ...) {
    va_list args;
    va_start(args, format);

    // Tạo bản sao để dùng cho file
    va_list args_copy;
    va_copy(args_copy, args);

    vprintf(format, args); // In ra màn hình
    if (logFile) vfprintf(logFile, format, args_copy); // Ghi ra file

    va_end(args_copy);
    va_end(args);
}

// ✅ Hiển thị menu chính
void run_menu(SystemState *S) {
    while (1) {
        log_print("\n--- MENU ---\n");
        log_print("1) Check safe state\n");
        log_print("2) Request resources\n");
        log_print("3) Print state\n");
        log_print("0) Exit\n");
        log_print("Choice: ");

        int c;
        if (scanf("%d", &c) != 1) break;
        if (c == 0) break;

        if (c == 1) {
            int seq[MAXN];
            if (is_safe_state(S, seq)) {
                log_print("SAFE sequence: ");
                for (int i = 0; i < S->n; i++)
                    log_print("P%d ", seq[i]);
                log_print("\n");
            } else {
                log_print("System is NOT safe.\n");
            }
        } 
        else if (c == 2) {
            int pid, req[MAXM];
            log_print("Enter pid: ");
            scanf("%d", &pid);
            log_print("Enter request (%d numbers): ", S->m);
            for (int j = 0; j < S->m; j++)
                scanf("%d", &req[j]);
            handle_request(S, pid, req);
        } 
        else if (c == 3) {
            print_state(S);
        }
    }
}

// ✅ Hàm main
int main(int argc, char **argv) {
    SystemState S = {0};
    char outputPath[128];

    // ✅ Tạo tên file output tự động dựa vào file input
    if (argc >= 2) {
        const char *inputPath = argv[1];
        const char *baseName = strrchr(inputPath, '/');
        if (baseName) baseName++; // Bỏ phần đường dẫn
        else baseName = inputPath;

        // Cắt phần .txt nếu có
        char nameOnly[64];
        strncpy(nameOnly, baseName, sizeof(nameOnly));
        nameOnly[sizeof(nameOnly) - 1] = '\0';
        char *dot = strrchr(nameOnly, '.');
        if (dot) *dot = '\0';

        snprintf(outputPath, sizeof(outputPath), "testdata/%s_out.txt", nameOnly);
    } else {
        strcpy(outputPath, "testdata/output.txt");
    }

    // ✅ Mở file output để ghi
    logFile = fopen(outputPath, "w");
    if (!logFile) {
        perror("❌ Không thể mở file output để ghi");
        return 1;
    }

    // ✅ Đọc dữ liệu đầu vào
    if (argc >= 2) {
        if (read_input_from_file(&S, argv[1]) != 0) {
            printf("❌ Không thể đọc file input: %s\n", argv[1]);
            fclose(logFile);
            return 1;
        }
    } else {
        read_input_from_stdin(&S);
    }

    // ✅ Kiểm tra dữ liệu hợp lệ
    if (validate_input(&S)) {
        log_print("Invalid data.\n");
        fclose(logFile);
        return 1;
    }

    compute_need(&S);

    // ✅ In ra trạng thái ban đầu
    log_print("=== Banker's Algorithm – Output Log ===\n");
    log_print("Reading input from file: %s\n", argc >= 2 ? argv[1] : "stdin");
    print_state(&S);

    // ✅ Chạy menu
    run_menu(&S);

    // ✅ Ghi log cuối cùng
    log_print("\n💾 Saved output to: %s\n", outputPath);
    fflush(logFile);
    fclose(logFile);

    return 0;
}

