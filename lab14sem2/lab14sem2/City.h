#pragma once
#include <iostream>
#include <string>
#include <limits>

struct City {
    std::string name;
    int population;

    City(const std::string& n = "", int p = 0) : name(n), population(p) {}

    // Оператор для сравнения городов по населению (ключ)
    bool operator==(const City& other) const {
        return population == other.population;
    }
};

namespace InputValidation {
    inline void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    inline bool getValidInt(int& value, int min = 0, int max = std::numeric_limits<int>::max()) {
        while (true) {
            if (std::cin >> value && value >= min && value <= max) {
                return true;
            }

            if (std::cin.fail()) {
                std::cout << "Ошибка: введите целое число: ";
                clearInputBuffer();
            }
            else {
                std::cout << "Ошибка: значение должно быть между " << min << " и " << max << ": ";
            }
        }
    }

    inline bool getValidString(std::string& value, bool allowEmpty = false) {
        std::getline(std::cin, value);

        if (!allowEmpty && value.empty()) {
            std::cout << "Ошибка: строка не может быть пустой: ";
            return getValidString(value, allowEmpty);
        }

        return true;
    }
}