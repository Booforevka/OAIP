#include "Lists.h"
#include "City.h"
#include <iostream>
#include <stdexcept>
#include "Windows.h"

namespace listx {
    bool Object::insert(void* data) {
        setlocale(LC_ALL, "Rus");
        SetConsoleCP(1251);

        if (!data) return false;

        
        City* newCity = static_cast<City*>(data);
        Element* existing = search(data);

        if (existing) {
            City* existingCity = static_cast<City*>(existing->data);
            
            if (existingCity->name == newCity->name && existingCity->population == newCity->population) {
                std::cout << "Город \"" << newCity->name << "\" с населением " << newCity->population
                    << " уже существует. Заменить? (y/n): ";
                char choice;
                std::cin >> choice;
                if (choice == 'y' || choice == 'Y') {
                    
                    delete existingCity;
                    existing->data = data;
                    std::cout << "Данные города обновлены.\n";
                    return true;
                }
                else {
                    std::cout << "Операция отменена.\n";
                    return false;
                }
            }
        }

        try {
            head = new Element(nullptr, data, head);
            if (head->next) head->next->prev = head;
            return true;
        }
        catch (const std::bad_alloc& e) {
            std::cerr << "Ошибка при выделении памяти: " << e.what() << std::endl;
            return false;
        }
    }

    Element* Object::search(void* data) {
        if (!data) return nullptr;

        City* searchCity = static_cast<City*>(data);
        Element* current = head;

        while (current) {
            try {
                City* currentCity = static_cast<City*>(current->data);

                
                if (currentCity->population == searchCity->population) {
                    
                    if (searchCity->name.empty() || currentCity->name == searchCity->name) {
                        return current;
                    }
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка при поиске: " << e.what() << std::endl;
                return nullptr;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool Object::deleteByElement(Element* e) {
        if (!e) return false;

        try {
            if (e->next) e->next->prev = e->prev;
            if (e->prev) e->prev->next = e->next;
            else head = e->next;

            
            if (e->data) {
                delete static_cast<City*>(e->data);
            }
            delete e;
            return true;
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка при удалении элемента: " << e.what() << std::endl;
            return false;
        }
    }

    bool Object::deleteByData(void* data) {
        if (!data) return false;

        City* searchCity = static_cast<City*>(data);
        Element* current = head;
        bool deleted = false;

        
        bool deleteAll = searchCity->name.empty();

        if (deleteAll) {
            std::cout << "Удаление всех городов с населением " << searchCity->population << "...\n";
        }

        while (current) {
            Element* next = current->next;
            City* city = static_cast<City*>(current->data);

            bool shouldDelete = (city->population == searchCity->population);

            if (!deleteAll) {
                shouldDelete = shouldDelete && (city->name == searchCity->name);
            }

            if (shouldDelete) {
                std::cout << "Удален город: " << city->name << " (Население: " << city->population << ")\n";
                deleteByElement(current);
                deleted = true;

                if (!deleteAll) break; 
            }

            current = next;
        }

        return deleted;
    }


    Element* Object::getLast() {
        Element* current = head;
        Element* last = head;

        while (current) {
            last = current;
            current = current->next;
        }
        return last;
    }

    Object create() {
        return *(new Object());
    }

    void Object::scan() {
        Element* current = head;

        if (!current) {
            std::cout << "пусто";
            return;
        }

        int count = 0;
        while (current && count < 100) { // Ограничиваем вывод
            try {
                City* city = static_cast<City*>(current->data);
                std::cout << city->name << " (" << city->population << ")";

                current = current->next;
                if (current) std::cout << " -> ";
                count++;
            }
            catch (const std::exception& e) {
                std::cerr << "[Ошибка данных]";
                current = current->next;
            }
        }

        if (count >= 100) {
            std::cout << " ... (показаны первые 100 элементов)";
        }
    }
}