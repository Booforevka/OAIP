#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <fstream>
#include <limits>

using namespace std;
using namespace std::chrono;


int getHoarBorder(int A[], int sm, int em) {
    int i = sm - 1, j = em + 1;
    int brd = A[sm], buf;
    while (i < j) {
        while (A[--j] > brd);
        while (A[++i] < brd);
        if (i < j) {
            buf = A[j];
            A[j] = A[i];
            A[i] = buf;
        }
    }
    return j;
}


void sortHoar(int A[], int sm, int em) {
    if (sm < em) {
        int hb = getHoarBorder(A, sm, em);
        sortHoar(A, sm, hb);
        sortHoar(A, hb + 1, em);
    }
}


void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    
    int* L = new int[n1];
    int* R = new int[n2];

    
    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    
    int i = 0; 
    int j = 0; 
    int k = l; 

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    delete[] L;
    delete[] R;
}


void sortMerge(int arr[], int l, int r) {
    if (l < r) {
        
        int m = l + (r - l) / 2;

        
        sortMerge(arr, l, m);
        sortMerge(arr, m + 1, r);

        
        merge(arr, l, m, r);
    }
}


void sortMerge(int arr[], int n) {
    sortMerge(arr, 0, n - 1);
}


void fillRandomArray(int arr[], int size, int max_val = 10000) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % max_val + 1;
    }
}


int createArrayC(int A[], int B[], int C[], int size) {
    int k = 0;
    for (int i = 0; i < size; i++) {
        if (A[i] % 2 != 0) {
            C[k++] = A[i];
        }
        if (B[i] % 2 == 0) {
            C[k++] = B[i];
        }
    }
    return k; 
}


void copyArray(int src[], int dest[], int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}


void printArray(int arr[], int size, int limit = 20) {
    if (size <= limit) {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
    }
    else {
        for (int i = 0; i < limit / 2; i++) {
            cout << arr[i] << " ";
        }
        cout << "... ";
        for (int i = size - limit / 2; i < size; i++) {
            cout << arr[i] << " ";
        }
    }
    cout << endl << "Всего элементов: " << size << endl;
}


void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Главное меню
void showMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Создать массивы A и B" << endl;
    cout << "2. Показать массивы A и B" << endl;
    cout << "3. Создать массив C (нечетные из A + четные из B)" << endl;
    cout << "4. Показать массив C" << endl;
    cout << "5. Отсортировать массив C (слиянием)" << endl;
    cout << "6. Отсортировать массив C (Хоара)" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

int main() {
    srand(time(0));
    setlocale(LC_ALL, "rus");
    int* A = nullptr;
    int* B = nullptr;
    int* C = nullptr;
    int current_size = 0;
    int c_size = 0;
    bool arrays_created = false;
    bool c_created = false;

    int choice;
    do {
        showMenu();
        cin >> choice;
        if (cin.fail()) {
            cout << "Неверный ввод. Пожалуйста, введите число из меню." << endl;
            clearInput(); 
            choice = -1; 
            continue; 
        }
        clearInput();

        switch (choice) {
        case 1: {
            cout << "Введите размер массивов A и B: ";
            cin >> current_size;
            clearInput();

            if (A != nullptr) delete[] A;
            if (B != nullptr) delete[] B;

            A = new int[current_size];
            B = new int[current_size];

            fillRandomArray(A, current_size);
            fillRandomArray(B, current_size);

            arrays_created = true;
            c_created = false;
            cout << "Массивы A и B созданы (размер " << current_size << ")" << endl;
            break;
        }

        case 2: {
            if (!arrays_created) {
                cout << "Сначала создайте массивы A и B!" << endl;
                break;
            }

            cout << "Массив A: ";
            printArray(A, current_size,current_size);

            cout << "Массив B: ";
            printArray(B, current_size,current_size);
            break;
        }

        case 3: {
            if (!arrays_created) {
                cout << "Сначала создайте массивы A и B!" << endl;
                break;
            }

            if (C != nullptr) delete[] C;
            C = new int[2 * current_size]; 

            c_size = createArrayC(A, B, C, current_size);
            c_created = true;

            cout << "Массив C создан (размер " << c_size << ")" << endl;
            break;
        }

        case 4: {
            if (!c_created) {
                cout << "Сначала создайте массив C!" << endl;
                break;
            }

            cout << "Массив C: ";
            printArray(C, c_size,c_size);
            break;
        }

        case 5: {
            if (!c_created) {
                cout << "Сначала создайте массив C!" << endl;
                break;
            }

            int* C_copy = new int[c_size];
            copyArray(C, C_copy, c_size);

            auto start = high_resolution_clock::now();
            sortMerge(C_copy, c_size);
            auto stop = high_resolution_clock::now();
            auto duration = duration_cast<microseconds>(stop - start);

            cout << "Массив C отсортирован слиянием за " << duration.count() << " мкс" << endl;
            cout << "Первые и последние элементы: ";
            printArray(C_copy, c_size,1000);

            delete[] C_copy;
            break;
        }

        case 6: {
            if (!c_created) {
                cout << "Сначала создайте массив C!" << endl;
                break;
            }

            int* C_copy = new int[c_size];
            copyArray(C, C_copy, c_size);

            auto start = high_resolution_clock::now();
            sortHoar(C_copy, 0, c_size - 1);
            auto stop = high_resolution_clock::now();
            auto duration = duration_cast<microseconds>(stop - start);

            cout << "Массив C отсортирован Хоара за " << duration.count() << " мкс" << endl;
            cout << "Первые и последние элементы: ";
            printArray(C_copy, c_size,1000);

            delete[] C_copy;
            break;
        }



        case 0:
            cout << "Выход из программы..." << endl;
            break;

        default:
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }

    } while (choice != 0);

    
    if (A != nullptr) delete[] A;
    if (B != nullptr) delete[] B;
    if (C != nullptr) delete[] C;

    return 0;
}