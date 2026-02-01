#include "Hash_Chain.h"
#include "City.h"
#include <iostream>
#include <string>
#include <chrono>
#include "Windows.h"

using namespace std;
using namespace std::chrono;


int hf(void* d) {
    City* city = static_cast<City*>(d);
    return city->population;
}

void printCity(listx::Element* e) {
    if (e) {
        City* city = static_cast<City*>(e->data);
        cout << city->name << " (Население: " << city->population << ")";
    }
}

City* createCity(const string& name, int population) {
    try {
        return new City(name, population);
    }
    catch (const bad_alloc& e) {
        cerr << "Ошибка выделения памяти: " << e.what() << endl;
        return nullptr;
    }
}

void addCity(hashTC::Object& hashTable) {
    string name;
    int population;

    cout << "Введите название города: ";
    InputValidation::clearInputBuffer();
    if (!InputValidation::getValidString(name)) {
        cout << "Некорректное название города.\n";
        return;
    }

    cout << "Введите численность населения (100-50000000): ";
    if (!InputValidation::getValidInt(population, 100, 50000000)) {
        cout << "Некорректное значение населения.\n";
        return;
    }

    City* city = createCity(name, population);
    if (!city) {
        cout << "Не удалось создать город.\n";
        return;
    }

    if (hashTable.insert(city)) {
        cout << "Город \"" << name << "\" (население: " << population << ") добавлен.\n";
    }
    else {
        
        delete city; 
    }
}

void deleteCity(hashTC::Object& hashTable) {
    int population;
    string name;

    cout << "Введите численность населения (100-50000000): ";
    if (!InputValidation::getValidInt(population, 100, 50000000)) {
        cout << "Некорректное значение населения.\n";
        return;
    }

    cout << "Введите название города (Enter для удаления всех с данным населением): ";
    InputValidation::clearInputBuffer();
    InputValidation::getValidString(name, true);

    City* searchCity = createCity(name, population);
    if (!searchCity) {
        cout << "Не удалось создать объект для поиска.\n";
        return;
    }

    
    listx::Element* found = hashTable.search(searchCity);
    if (!found) {
        if (name.empty()) {
            cout << "Города с населением " << population << " не найдены.\n";
        }
        else {
            cout << "Город \"" << name << "\" с населением " << population << " не найден.\n";
        }
        delete searchCity;
        return;
    }

    
    cout << "\nНачинаем удаление...\n";
    if (hashTable.deleteByData(searchCity)) {
        cout << "Удаление выполнено успешно.\n";
    }
    else {
        cout << "Произошла ошибка при удалении.\n";
    }

    delete searchCity;
}

void searchCity(hashTC::Object& hashTable) {
    int population;
    string name;

    cout << "Введите численность населения для поиска (100-50000000): ";
    if (!InputValidation::getValidInt(population, 100, 50000000)) {
        cout << "Некорректное значение населения.\n";
        return;
    }

    cout << "Введите название города (Enter для поиска всех с данным населением): ";
    InputValidation::clearInputBuffer();
    InputValidation::getValidString(name, true); 

    City* searchCity = createCity(name, population);
    if (!searchCity) {
        cout << "Ошибка создания объекта для поиска.\n";
        return;
    }

    auto start = high_resolution_clock::now();
    listx::Element* result = hashTable.search(searchCity);
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<nanoseconds>(end - start);

    if (!result) {
        if (name.empty()) {
            cout << "Города с населением " << population << " не найдены.\n";
        }
        else {
            cout << "Город \"" << name << "\" с населением " << population << " не найден.\n";
        }
    }
    else {
        cout << "Найден город: ";
        printCity(result);
        cout << "\nВремя поиска: " << duration.count() << " наносекунд\n";

        
        if (name.empty()) {
            cout << "\nВсе города с населением " << population << ":\n";
            int count = 1;
            cout << "1. " << static_cast<City*>(result->data)->name << " (Население: "
                << static_cast<City*>(result->data)->population << ")\n";

            for (int i = 0; i < hashTable.size; i++) {
                listx::Element* current = hashTable.Hash[i].getFirst();
                while (current) {
                    City* city = static_cast<City*>(current->data);
                    if (city->population == population && current != result) {
                        count++;
                        cout << count << ". " << city->name << " (Население: " << city->population << ")\n";
                    }
                    current = current->next;
                }
            }

            cout << "Всего найдено городов с населением " << population << ": " << count << "\n";
            cout << "\nВремя поиска: " << duration.count() << " наносекунд\n";
        }
    }

    delete searchCity;
}

int main() {
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);

    int tableSize = 10;
    cout << "Введите размер хеш-таблицы (1-100): ";
    if (!InputValidation::getValidInt(tableSize, 1, 100)) {
        cout << "Используется размер по умолчанию: 10\n";
        tableSize = 10;
    }

    hashTC::Object hashTable = hashTC::create(tableSize, hf);
    int choice;

    cout << "\n=== Хеш-таблица городов (ключ: население) ===\n";

    while (true) {
        cout << "\nМеню:\n";
        cout << "1 - Показать содержимое хеш-таблицы\n";
        cout << "2 - Добавить город\n";
        cout << "3 - Удалить город\n";
        cout << "4 - Найти город (по населению или точному совпадению)\n";
        cout << "0 - Выход\n";
        cout << "Выберите действие: ";

        if (!InputValidation::getValidInt(choice, 0, 4)) {
            cout << "Неверный выбор.\n";
            continue;
        }

        switch (choice) {
        case 0:
            cout << "Завершение работы программы.\n";
            return 0;

        case 1:
            cout << "\n=== Содержимое хеш-таблицы ===\n";
            hashTable.Scan();
            break;

        case 2:
            addCity(hashTable);
            break;

        case 3:
            deleteCity(hashTable);
            break;

        case 4:
            cout << "\n=== Поиск города ===\n";
            cout << "Вы можете искать:\n";
            cout << "- По населению (оставив название пустым)\n";
            cout << "- По точному совпадению названия и населения\n";
            searchCity(hashTable);
            break;

        default:
            cout << "Неверный выбор.\n";
        }
    }

    return 0;
}