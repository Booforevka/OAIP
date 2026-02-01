#define _CRT_SECURE_NO_WARNINGS
#include "Hash.h"
#include <iostream>
#include <string>
#include <cstring>
#include <chrono>
#include"Windows.h"
using namespace std;
using namespace std::chrono;

struct AAA
{
    int key;
    char* mas;

    AAA(int k, const string& str)
    {
        key = k;
        mas = new char[str.length() + 1];
        strcpy(mas, str.c_str());
    }

    AAA() : key(0), mas(nullptr) {}

    ~AAA()
    {
        delete[] mas;
    }
};


int key(void* d)
{
    AAA* f = (AAA*)d;
    return f->key;
}


void AAA_print(void* d)
{
    AAA* element = (AAA*)d;
    cout << "ключ " << element->key << " - \"" << element->mas << "\"" << endl;
}


void interactiveMenu()
{
    cout << "Введите начальный размер хеш-таблицы (рекомендуется 16-32): ";
    int initialSize = getValidInteger("");

    if (initialSize < 4)
    {
        cout << "Минимальный размер таблицы: 4. Установлен размер 4." << endl;
        initialSize = 4;
    }

    Object H = create(initialSize, key);

    while (true)
    {
        cout << "\n======= МЕНЮ =======" << endl;
        cout << "1 - Вывод хеш-таблицы" << endl;
        cout << "2 - Добавление элемента" << endl;
        cout << "3 - Удаление элемента по ключу" << endl;
        cout << "4 - Поиск элемента по ключу" << endl;
        cout << "5 - Статистика таблицы" << endl;
        cout << "0 - Выход" << endl;
        cout << "===================" << endl;

        int choice = getValidInteger("Выберите действие: ");

        switch (choice)
        {
        case 0:
            cout << "Программа завершена." << endl;
            return;

        case 1:
            H.scan(AAA_print);
            break;

        case 2:
        {
            int k = getValidInteger("Введите ключ: ");
            string str = getValidString("Введите строку: ");

            AAA* a = new AAA(k, str);

            cout << "\nПопытка добавления элемента..." << endl;
            if (!H.insertWithReplace(a))
            {
                delete a;
            }

            if (H.needsResize())
            {
                H.resize();
            }
            break;
        }

        case 3:
        {
            int k = getValidInteger("Введите ключ для удаления: ");

            void* deleted = H.deleteByKey(k);
            if (deleted != NULL)
            {
                delete (AAA*)deleted;
            }
            break;
        }

        case 4:
        {
            int k = getValidInteger("Введите ключ для поиска: ");

            auto start = high_resolution_clock::now();
            void* found = H.search(k);
            auto end = high_resolution_clock::now();

            auto duration = duration_cast<nanoseconds>(end - start);

            if (found == NULL)
            {
                cout << "Элемент с ключом " << k << " не найден." << endl;
            }
            else
            {
                cout << "Элемент найден: ";
                AAA_print(found);
            }
            cout << "Время поиска: " << duration.count() << " наносекунд" << endl;
            break;
        }

        case 5:
            H.printStatistics();
            break;
        case 6:
        {
            int k = getValidInteger("Введите кол-во элементов = ");
            for (size_t i = 0; i < k; i++)
            {
                AAA* a = new AAA(int(i + rand() % 100000), to_string(i + rand() % 100));
                H.insertWithReplace(a);
                if (H.needsResize())
                {
                    H.resize();
                }
            }
        }
        default:
            cout << "Неверный выбор! Попробуйте еще раз." << endl;
            break;
        }
    }
}

int main()
{
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    interactiveMenu();

    return 0;
}