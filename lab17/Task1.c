#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

// печать массива
void print_arr(int* a, int n);

// а) пузырьковая
void sort_bubble(int* ptrarr, int n);

// б) шейкерная
void sort_kokteil(int* ptrarr, int n);

// в) простым выбором
void sort_select(int* ptrarr, int n);

// г) вставками
void sort_insert(int* ptrarr, int n);

int main() {
    setlocale(LC_CTYPE, "RUS");

    int n;
    printf("Введите размер массива -> ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка размера\n");
        return 1;
    }

    int* a = (int*)malloc(n * sizeof(int));
    int* b = (int*)malloc(n * sizeof(int));
    if (!a || !b) { 
        puts("error"); 
        return -1; 
    }

    srand(time(0));
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 101 - 50; // от -50 до 50
        b[i] = a[i];
    }

    printf("\nИсходный:\n");
    print_arr(a, n);

    sort_bubble(b, n);
    printf("\nПузырьковая:\n"); print_arr(b, n);

    for (int i = 0; i < n; i++) b[i] = a[i];
    sort_kokteil(b, n);
    printf("Шейкерная:\n"); print_arr(b, n);

    for (int i = 0; i < n; i++) b[i] = a[i];
    sort_select(b, n);
    printf("Выбором:\n"); print_arr(b, n);

    for (int i = 0; i < n; i++) b[i] = a[i];
    sort_insert(b, n);
    printf("Вставками:\n"); print_arr(b, n);

    free(a);
    free(b);
    return 0;
}

void print_arr(int* a, int n) {
    for (int i = 0; i < n; i++)
        printf("%4d", a[i]);
    printf("\n");
}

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

void sort_kokteil(int* ptrarr, int n) {
    int left = 0, right = n - 1;
    while (left < right) {
        // проход слева направо — максимум уходит вправо
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
            }
        }
        right--;
        // проход справа налево — минимум уходит влево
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

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (ptrarr[j] < ptrarr[min])
                min = j;
        if (min != i) {
            int tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min];
            ptrarr[min] = tmp;
        }
    }
}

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