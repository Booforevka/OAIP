#include "Hash_Chain.h"
#include "City.h"
#include <iostream>
#include <stdexcept>

namespace hashTC {
    Object create(int size, int(*f)(void*)) {
        if (size <= 0) size = 1;

        try {
            return *(new Object(size, f));
        }
        catch (const std::bad_alloc& e) {
            std::cerr << "Ошибка при создании хеш-таблицы: " << e.what() << std::endl;
            throw;
        }
    }

    int Object::hashFunction(void* data) {
        if (!data || size <= 0) return 0;

        try {
            City* city = static_cast<City*>(data);

            
            unsigned int hash = static_cast<unsigned int>(city->population);

            
            if (!city->name.empty()) {
                for (char c : city->name) {
                    hash ^= static_cast<unsigned char>(c);
                    hash = (hash << 1) | (hash >> 31); 
                }
            }

            
            return abs(static_cast<int>(hash)) % size;

        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка в хеш-функции: " << e.what() << std::endl;
            return 0;
        }
    }

    bool Object::insert(void* data) {
        if (!data) return false;

        try {
            int index = hashFunction(data);
            return Hash[index].insert(data);
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка при вставке: " << e.what() << std::endl;
            return false;
        }
    }

    bool hashTC::Object::deleteByData(void* data) {
        if (!data) return false;

        try {
            City* searchCity = static_cast<City*>(data);
            bool deleted = false;
            int deletedCount = 0;

            if (searchCity->name.empty()) {
                
                for (int i = 0; i < size; i++) {
                    
                    if (Hash[i].getFirst() != nullptr) {
                        bool chainDeleted = Hash[i].deleteByData(data);
                        if (chainDeleted) {
                            deleted = true;
                            deletedCount++;
                            
                        }
                    }
                }
                if (deletedCount > 0) {
                    std::cout << "Удалено записей из " << deletedCount << " ячеек.\n";
                }
                return deleted;
            }
            else {
                
                int index = hashFunction(data);
                std::cout << "Удаление в ячейке " << index << "...\n";
                return Hash[index].deleteByData(data);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка при удалении: " << e.what() << std::endl;
            return false;
        }
    }

    listx::Element* Object::search(void* data) {
        if (!data) return nullptr;

        try {
            City* searchCity = static_cast<City*>(data);

            if (searchCity->name.empty()) {
                for (int i = 0; i < size; i++) {
                    listx::Element* current = Hash[i].getFirst();
                    while (current) {
                        City* currentCity = static_cast<City*>(current->data);
                        if (currentCity->population == searchCity->population) {
                            return current; 
                        }
                        current = current->next;
                    }
                }
                return nullptr;
            }
            else {
                
                int index = hashFunction(data);
                return Hash[index].search(data);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка при поиске: " << e.what() << std::endl;
            return nullptr;
        }
    }

    void Object::Scan() {
        if (!Hash || size <= 0) {
            std::cout << "Хеш-таблица пуста или повреждена" << std::endl;
            return;
        }

        try {
            bool isEmpty = true;
            int totalElements = 0;

            for (int i = 0; i < size; i++) {
                std::cout << "Ячейка " << i << ": ";
                if (Hash[i].getFirst() != nullptr) {
                    Hash[i].scan();
                    isEmpty = false;

                    
                    listx::Element* current = Hash[i].getFirst();
                    int chainLength = 0;
                    while (current) {
                        chainLength++;
                        totalElements++;
                        current = current->next;
                    }
                    std::cout << " [" << chainLength << " элемент(ов)]";
                }
                else {
                    std::cout << "пусто";
                }
                std::cout << '\n';
            }

            if (isEmpty) {
                std::cout << "Хеш-таблица полностью пуста\n";
            }
            else {
                std::cout << "\nВсего элементов в таблице: " << totalElements << "\n";
                std::cout << "Коэффициент заполнения: " << (double)totalElements / size << "\n";
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка при сканировании: " << e.what() << std::endl;
        }
    }
}