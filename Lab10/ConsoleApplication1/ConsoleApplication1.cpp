#include <iostream>

int main() {
    // Исходный массив
    int array[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    int size = sizeof(array) / sizeof(array[0]);

    // Новый массив для хранения результатов
    int new_array[13]; // 10 - 5 (удаляем) + 3 (добавляем)
    int new_size = 0;  // Счетчик для нового массива

    int odd_count = 0; // Счетчик нечетных элементов
    for (int i = 0; i < size; ++i) {
        // Удаление первых пяти нечетных элементов
        if (array[i] % 2 != 0) {
            if (odd_count < 5) {
                odd_count++;
                continue; // Пропускаем этот элемент
            }
        }
        // Добавляем элемент в новый массив
        new_array[new_size++] = array[i];
    }

    // Добавляем три нуля в конец нового массива
    for (int i = 0; i < 3; ++i) {
        new_array[new_size++] = 0;
    }

    // Вывод нового массива
    std::cout << "Новый массив: ";
    for (int i = 0; i < new_size; ++i) {
        std::cout << new_array[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
