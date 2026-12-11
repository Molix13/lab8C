
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void compact(int *row, int n) {
    int k = 0;

    for (int i = 0; i < n; i++)
        if (row[i] != 0)
            row[k++] = row[i];

    while (k < n)
        row[k++] = 0;
}

void shift_left(int *row, int n, int *score) {
    compact(row, n);

    for (int i = 0; i < n - 1; i++) {
        if (row[i] != 0 && row[i] == row[i + 1]) {
            row[i] *= 2;
            *score += row[i];
            row[i + 1] = 0;
            i++;
        }
    }

    compact(row, n);
}

void reverse_rows(int *a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n / 2; j++) {
            int k = i * n + j;
            int l = i * n + n - 1 - j;

            int tmp = a[k];
            a[k] = a[l];
            a[l] = tmp;
        }
    }
}

void transpose(int *a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int tmp = a[i * n + j];
            a[i * n + j] = a[j * n + i];
            a[j * n + i] = tmp;
        }
    }
}

void move(int *a, int n, char key, int *score) {
    if (key == 'w' || key == 's')
        transpose(a, n);

    if (key == 'd' || key == 's')
        reverse_rows(a, n);

    for (int i = 0; i < n; i++)
        shift_left(a + i * n, n, score);

    if (key == 'd' || key == 's')
        reverse_rows(a, n);

    if (key == 'w' || key == 's')
        transpose(a, n);
}

void spawn(int *a, int n) {
    int empty = 0;

    for (int i = 0; i < n * n; i++)
        if (a[i] == 0)
            empty++;

    if (empty == 0)
        return;

    int k = rand() % empty;

    for (int i = 0; i < n * n; i++) {
        if (a[i] == 0) {
            if (k == 0) {
                a[i] = (rand() % 10 == 0) ? 4 : 2;
                return;
            }
            k--;
        }
    }
}

int can_move(const int *a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x = a[i * n + j];

            if (x == 0)
                return 1;

            if (j + 1 < n && x == a[i * n + j + 1])
                return 1;

            if (i + 1 < n && x == a[(i + 1) * n + j])
                return 1;
        }
    }

    return 0;
}

void print_board(const int *a, int n, int score) {
    printf("\033[H\033[J");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%6d", a[i * n + j]);

        printf("\n");
    }

    printf("\nscore: %d\n", score);
    printf("w/a/s/d - move, u - undo, q - quit\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s N (2..50)\n", argv[0]);
        return 1;
    }

    char *end;
    long size = strtol(argv[1], &end, 10);

    if (*end != '\0' || size < 2 || size > 50) {
        printf("Invalid board size (2..50).\n");
        return 1;
    }

    int n = (int)size;
    size_t cells = (size_t)n * n;
    size_t step = cells + 1;

    int *a = calloc(cells, sizeof(int));

    if (a == NULL)
        return 1;

    int *history = NULL;
    size_t count = 0;
    int score = 0;

    srand((unsigned)time(NULL));

    spawn(a, n);
    spawn(a, n);

    while (1) {
        print_board(a, n, score);

        int active = can_move(a, n);

        if (!active)
            printf("Game over! Undo or quit.\n");

        printf("> ");
        fflush(stdout);

        char key;

        if (scanf(" %c", &key) != 1 || key == 'q')
            break;

        if (key == 'u') {
            if (count > 0) {
                count--;

                int *saved = history + count * step;

                memcpy(a, saved, cells * sizeof(int));
                score = saved[cells];
            }

            continue;
        }

        if (!active || (key != 'w' && key != 'a' &&
                        key != 's' && key != 'd'))
            continue;

        int *tmp = realloc(
            history,
            (count + 1) * step * sizeof(int)
        );

        if (tmp == NULL) {
            printf("Not enough memory.\n");
            break;
        }

        history = tmp;

        int *saved = history + count * step;

        memcpy(saved, a, cells * sizeof(int));
        saved[cells] = score;

        move(a, n, key, &score);

        if (memcmp(a, saved, cells * sizeof(int)) != 0) {
            count++;
            spawn(a, n);
        }
    }

    free(history);
    free(a);

    return 0;
}
