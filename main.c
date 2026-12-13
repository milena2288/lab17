#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

int task2();
int* full_array(int *ptrarr, int n);
int put_array(int *ptrarr, int n);
void sort_bubble(int *ptrarr, int n);
void sort_kokteil(int *a, int n);
void sort_select(int *arr, int n);
void sort_insert(int *A, int n);

int main() {
    setlocale(LC_CTYPE, "RUS");
    task2();
    return 0;
}

int task2() {
    int *ptrarr, *copy;
    int size;
    clock_t t;
    double time;

    printf("Введите размер массива > ");
    scanf("%d", &size);
    if (size < 1) {
        printf("Размер массива должен быть не меньше 1\n");
        return 0;
    }

    ptrarr = (int*)malloc(size * sizeof(int));
    copy = (int*)malloc(size * sizeof(int));

    full_array(ptrarr, size);
    if (size <= 20) {
        printf("Исходный массив:\n");
        put_array(ptrarr, size);
    }

    for (int i = 0; i < size; i++)
        copy[i] = ptrarr[i];
    t = clock();
    sort_bubble(copy, size);
    time = (clock() - t) * 1. / CLOCKS_PER_SEC;
    printf("Пузырьком: %.6f с\n", time);
    if (size <= 20)
        put_array(copy, size);

    for (int i = 0; i < size; i++)
        copy[i] = ptrarr[i];
    t = clock();
    sort_kokteil(copy, size);
    time = (clock() - t) * 1. / CLOCKS_PER_SEC;
    printf("Коктейльная: %.6f с\n", time);
    if (size <= 20)
        put_array(copy, size);

    for (int i = 0; i < size; i++)
        copy[i] = ptrarr[i];
    t = clock();
    sort_select(copy, size);
    time = (clock() - t) * 1. / CLOCKS_PER_SEC;
    printf("Выбором: %.6f с\n", time);
    if (size <= 20)
        put_array(copy, size);

    for (int i = 0; i < size; i++)
        copy[i] = ptrarr[i];
    t = clock();
    sort_insert(copy, size);
    time = (clock() - t) * 1. / CLOCKS_PER_SEC;
    printf("Вставками: %.6f с\n", time);
    if (size <= 20)
        put_array(copy, size);

    free(ptrarr);
    free(copy);
    return 0;
}

int* full_array(int *ptrarr, int n) {
    for (int i = 0; i < n; i++)
        ptrarr[i] = n - i;
    return ptrarr;
}

int put_array(int *ptrarr, int n) {
    for (int i = 0; i < n; i++)
        printf("%4d", ptrarr[i]);
    printf("\n");
    return n;
}

// задание 1
void sort_bubble(int *ptrarr, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (ptrarr[j] > ptrarr[j + 1]) {
                int tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
            }
}

void sort_kokteil(int *a, int n) {
    int iLeft = 1, iRight = n - 1;
    while (iLeft <= iRight) {
        for (int j = iLeft; j <= iRight; j++)
            if (a[j] < a[j - 1]) {
                int x = a[j];
                a[j] = a[j - 1];
                a[j - 1] = x;
            }
        iRight = iRight - 1;
        for (int j = iRight; j >= iLeft; j--)
            if (a[j] < a[j - 1]) {
                int x = a[j];
                a[j] = a[j - 1];
                a[j - 1] = x;
            }
        iLeft = iLeft + 1;
    }
}

void sort_select(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[imin])
                imin = j;
        int temp = arr[i];
        arr[i] = arr[imin];
        arr[imin] = temp;
    }
}

void sort_insert(int *A, int n) {
    for (int i = 1; i < n; i++) {
        int temp = A[i];
        int j = i;
        while (j > 0 && A[j - 1] > temp) {
            A[j] = A[j - 1];
            j = j - 1;
        }
        A[j] = temp;
    }
}
