#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int* full_array(int* ptrarr, int size);
int put_array(int* ptrarr, int size);
void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main() {
    setlocale(LC_CTYPE, "RUS");

    int size;
    double time1;

    printf("Введите размер массива -> ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка размера\n");
        return 1;
    }

    int* ptrarr = (int*)malloc(size * sizeof(int));
    if (ptrarr == NULL) {
        puts("error");
        return -1;
    }

    srand(time(0));

    // пузырьковая
    full_array(ptrarr, size);
    clock_t t = clock();
    sort_bubble(ptrarr, size);
    time1 = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\nПузырьковая: %.6f сек\n", time1);
    put_array(ptrarr, size);

    // шейкерная
    full_array(ptrarr, size);
    t = clock();
    sort_kokteil(ptrarr, size);
    time1 = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\nШейкерная: %.6f сек\n", time1);
    put_array(ptrarr, size);

    // выбором
    full_array(ptrarr, size);
    t = clock();
    sort_select(ptrarr, size);
    time1 = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\nВыбором: %.6f сек\n", time1);
    put_array(ptrarr, size);

    // вставками
    full_array(ptrarr, size);
    t = clock();
    sort_insert(ptrarr, size);
    time1 = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\nВставками: %.6f сек\n", time1);
    put_array(ptrarr, size);

    free(ptrarr);
    return 0;
}

// заполнение массива
int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = rand() % 1001 - 500;
    }
    return ptrarr;
}

// вывод массива
int put_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%5d", ptrarr[i]);
    }
    printf("\n");
    return 0;
}

// сортировка пузырьком
void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
            }
        }
    }
}

// шейкерная сортировка
void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (ptrarr[i] < ptrarr[i - 1]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i - 1];
                ptrarr[i - 1] = tmp;
            }
        }
        left++;
    }
}

// сортировка выбором
void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min]) {
                min = j;
            }
        }

        if (min != i) {
            int tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min];
            ptrarr[min] = tmp;
        }
    }
}

// сортировка вставками
void sort_insert(int* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        int key = ptrarr[i];
        int j = i - 1;

        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }

        ptrarr[j + 1] = key;
    }
}
