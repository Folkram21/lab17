#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int* full_array(int* ptrarr, int size);
void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main() {
    setlocale(LC_CTYPE, "RUS");

    int sizes[3] = { 100, 1000, 10000 };
    int* ptrarr;
    int* backup;
    int s, i;
    clock_t t;
    double time;

    srand(0);

    for (s = 0; s < 3; s++) {
        int size = sizes[s];

        ptrarr = (int*)malloc(size * sizeof(int));
        backup = (int*)malloc(size * sizeof(int));
        if (ptrarr == NULL || backup == NULL) {
            puts("error");
            return -1;
        }

        full_array(backup, size);

        printf("\n=== Размер %d ===\n", size);

        // пузырьковая
        for (i = 0; i < size; i++) ptrarr[i] = backup[i];
        t = clock();
        sort_bubble(ptrarr, size);
        time = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        printf("Пузырьковая : %.6f сек\n", time);

        // коктейльная
        for (i = 0; i < size; i++) ptrarr[i] = backup[i];
        t = clock();
        sort_kokteil(ptrarr, size);
        time = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        printf("Коктейльная : %.6f сек\n", time);

        // выбором
        for (i = 0; i < size; i++) ptrarr[i] = backup[i];
        t = clock();
        sort_select(ptrarr, size);
        time = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        printf("Выбором     : %.6f сек\n", time);

        // вставками
        for (i = 0; i < size; i++) ptrarr[i] = backup[i];
        t = clock();
        sort_insert(ptrarr, size);
        time = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        printf("Вставками   : %.6f сек\n", time);

        free(ptrarr);
        free(backup);
    }

    return 0;
}

int* full_array(int* ptrarr, int size) {
    int i;

    for (i = 0; i < size; i++) {
        ptrarr[i] = rand() % 1001 - 500;
    }

    return ptrarr;
}

void sort_bubble(int* ptrarr, int n) {
    int i;
    int j;
    int tmp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
            }
        }
    }
}

void sort_kokteil(int* ptrarr, int n) {
    int left;
    int right;
    int i;
    int tmp;

    left = 0;
    right = n - 1;

    while (left < right) {
        for (i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
            }
        }
        right--;

        for (i = right; i > left; i--) {
            if (ptrarr[i] < ptrarr[i - 1]) {
                tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i - 1];
                ptrarr[i - 1] = tmp;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n) {
    int i;
    int j;
    int min;
    int tmp;

    for (i = 0; i < n - 1; i++) {
        min = i;

        for (j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min]) {
                min = j;
            }
        }

        if (min != i) {
            tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min];
            ptrarr[min] = tmp;
        }
    }
}

void sort_insert(int* ptrarr, int n) {
    int i;
    int j;
    int key;

    for (i = 1; i < n; i++) {
        key = ptrarr[i];
        j = i - 1;

        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }

        ptrarr[j + 1] = key;
    }
}
