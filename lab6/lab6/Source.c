#include <stdio.h>
#include <math.h>

void task1(void);
void task2(void);
void task3(void);
void task4(void);
void task5(void);

int main(void) {
    int choice;
    do {
        printf("Task 1\n");
        printf("Task 2\n");
        printf("Task 3\n");
        printf("Task 4\n");
        printf("Task 5\n");
        printf("0 - Exit\n");
        printf("Select task: ");
        scanf_s("%d", &choice);

        switch (choice) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 5: task5(); break;
        case 0: printf("Program exited.\n"); break;
        default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void task1(void) {
    int n;
    double a[50];

    printf("\nTask 1\n");
    printf("Enter order n: ");
    scanf_s("%d", &n);

    if (n < 1 || n > 50) {
        printf("Error: invalid n.\n");
        return;
    }

    printf("Enter %d real numbers:\n", n);
    for (int i = 0; i < n; i++) {
        scanf_s("%lf", &a[i]);
    }

    printf("Resulting matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int idx = (i + j) % n;
            printf("%.2lf\t", a[idx]);
        }
        printf("\n");
    }
}

void task2(void) {
    int n;
    double a[100], sum = 0.0;

    printf("\nTask 2\n");
    printf("Enter number of elements: ");
    scanf_s("%d", &n);

    if (n < 1 || n > 100) {
        printf("Error: invalid n.\n");
        return;
    }

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf_s("%lf", &a[i]);
        sum += a[i];
    }

    double abs_sum = fabs(sum);
    printf("Sum of elements: %.2lf\n", sum);
    if (abs_sum >= 1000.0 && abs_sum < 10000.0) {
        printf("Yes, the sum is a four-digit number.\n");
    }
    else {
        printf("No, the sum is not a four-digit number.\n");
    }
}

void task3(void) {
    int n;
    double mat[50][50];
    const double eps = 1e-9;

    printf("\nTask 3\n");
    printf("Enter matrix size n: ");
    scanf_s("%d", &n);

    if (n < 1 || n > 50) {
        printf("Error: invalid size.\n");
        return;
    }

    printf("Enter %d x %d matrix elements:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf_s("%lf", &mat[i][j]);
        }
    }

    int rows_ok = 1;
    for (int r1 = 0; r1 < n && rows_ok; r1++) {
        for (int r2 = r1 + 1; r2 < n; r2++) {
            double dot = 0.0;
            for (int c = 0; c < n; c++) {
                dot += mat[r1][c] * mat[r2][c];
            }
            if (fabs(dot) > eps) {
                rows_ok = 0;
                break;
            }
        }
    }

    int cols_ok = 1;
    for (int c1 = 0; c1 < n && cols_ok; c1++) {
        for (int c2 = c1 + 1; c2 < n; c2++) {
            double dot = 0.0;
            for (int r = 0; r < n; r++) {
                dot += mat[r][c1] * mat[r][c2];
            }
            if (fabs(dot) > eps) {
                cols_ok = 0;
                break;
            }
        }
    }

    printf("Distinct rows dot product is zero: %s\n", rows_ok ? "YES" : "NO");
    printf("Distinct columns dot product is zero: %s\n", cols_ok ? "YES" : "NO");
}

void task4(void) {
    int n;
    int a[50][50];

    printf("\nTask 4\n");
    printf("Enter square array size n (1..50): ");
    scanf_s("%d", &n);

    if (n < 1 || n > 50) {
        printf("Error: invalid size.\n");
        return;
    }

    printf("Enter %d x %d integer elements:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf_s("%d", &a[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        a[i][n - 1 - i] = 100;
    }

    printf("Updated array:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d\t", a[i][j]);
        }
        printf("\n");
    }
}

void task5(void) {
    int m, n;
    char grid[50][50];

    printf("\nTask 5\n");
    printf("Enter rows m and columns n (1..50): ");
    scanf_s("%d %d", &m, &n);

    if (m < 1 || m > 50 || n < 1 || n > 50) {
        printf("Error: invalid dimensions.\n");
        return;
    }

    printf("Enter grid characters ('.' for empty):\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf_s(" %c", &grid[i][j], 1);
        }
    }

    char types[100];
    int counts[100] = { 0 };
    int type_count = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            char ch = grid[i][j];
            if (ch == '.') {
                continue;
            }

            int is_top = (i == 0) || (grid[i - 1][j] != ch);
            int is_left = (j == 0) || (grid[i][j - 1] != ch);

            if (is_top && is_left) {
                int found_idx = -1;
                for (int k = 0; k < type_count; k++) {
                    if (types[k] == ch) {
                        found_idx = k;
                        break;
                    }
                }
                if (found_idx == -1) {
                    types[type_count] = ch;
                    counts[type_count] = 1;
                    type_count++;
                }
                else {
                    counts[found_idx]++;
                }
            }
        }
    }

    printf("Rectangle counts by type:\n");
    for (int k = 0; k < type_count; k++) {
        printf("%c-rectangles: %d\n", types[k], counts[k]);
    }
}