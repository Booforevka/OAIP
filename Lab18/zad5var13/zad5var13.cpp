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


int findsum(int n, int** arr) {
    int sum = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            sum += arr[i][j];
        }
    }

    return sum;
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
        printf_s("Сумма элементов ниже главной диагонали %d = %d\n", i + 1, findsum(n, arr));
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
    int n;
    printf_s("Введите размер матрицы = ");
    std::cin >> n;
    int** matrix1 = newarr(n);
    int** matrix2 = newarr(n);
    int** matrix3 = newarr(n);
    manyarr(n, 3, matrix1, matrix2, matrix3);
    return 0;
}
