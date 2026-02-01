#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstdarg>


int** newarr(int n) {

    int** arr = new int* [n];
    for (int i = 0; i < n; ++i) {
        arr[i] = new int[n];
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            arr[i][j] = rand() % 100 - 50; 
        }
    }
    return arr;
}


int findMin(int n, int** arr) {
    int min = arr[0][0];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (arr[i][j] < min) {
                min = arr[i][j];
            }
        }
    }

    return min;
}


void vyvod(int n, int** arr) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            printf_s("%d ", arr[i][j]);
        }
        printf_s("\n");
    }
}


void manyarr(int n, int n2, ...) {
    va_list ptr;
    va_start(ptr, n2);

    for (int i = 0; i < n2; ++i) {
        int** arr = va_arg(ptr, int**);
        printf_s("Матрица %d:\n", i + 1);
        vyvod(n, arr);
        printf_s("Минимальный элемент матрицы %d = %d\n", i + 1, findMin(n, arr));
        for (int j = 0; j < n; ++j) {
            delete[] arr[j];
        }
        delete[] arr;
    }

    va_end(ptr);
}

int main() {
    srand(time(0)); 
    setlocale(LC_ALL, "rus");
    int n = 3;
    int** matrix1 = newarr(n);
    int** matrix2 = newarr(n);
    int** matrix3 = newarr(n);
    manyarr(n, n, matrix1, matrix2, matrix3);
    return 0;
}
