#include "Hash.h"
#include <iostream>
#include <sstream>
#include <iomanip>


int HashFunction(int key, int size, int p)
{
    double key2 = 5 * ((0.6180339887499 * key) - int((0.6180339887499 * key)));
    return (p + key) % size;
}


int Next_hash(int hash, int size, int p)
{
    return (hash + 5 * p + 3 * p * p) % size;
}

Object create(int size, int(*getkey)(void*))
{
    return *(new Object(size, getkey));
}

Object::Object(int size, int(*getkey)(void*))
{
    N = 0;
    this->size = size;
    this->getKey = getkey;
    this->loadFactor = 0.0;
    this->collisionCount = 0;
    this->data = new void* [size];
    for (int i = 0; i < size; ++i)
        data[i] = NULL;
}

Object::~Object()
{
    delete[] data;
}

bool Object::needsResize()
{
    return (double)N / size >= 0.8;
}

bool Object::keyExists(int key)
{
    return search(key) != NULL;
}

void Object::rehash(int newSize)
{
    void** oldData = data;
    int oldSize = size;
    int oldN = N;


    data = new void* [newSize];
    size = newSize;
    N = 0;
    collisionCount = 0;

    for (int i = 0; i < newSize; ++i)
        data[i] = NULL;


    for (int i = 0; i < oldSize; ++i)
    {
        if (oldData[i] != NULL && oldData[i] != DEL)
        {
            insert(oldData[i]);
        }
    }

    delete[] oldData;
    std::cout << "Таблица увеличена с " << oldSize << " до " << newSize
        << " элементов." << std::endl;
}

void Object::resize()
{
    rehash(size * 2);
}

int Object::findFreeSlot()
{
    for (int i = 0; i < size; i++)
    {
        if (data[i] == NULL || data[i] == DEL)
        {
            return i;
        }
    }
    return -1; 
}

void* Object::replaceElement(int key, void* newElement)
{
    int index = searchInd(key);
    if (index >= 0)
    {
        void* oldElement = data[index];
        data[index] = newElement;
        std::cout << "Элемент с ключом " << key << " заменен." << std::endl;
        return oldElement;
    }
    return NULL;
}

bool Object::insertWithReplace(void* d)
{
    if (d == NULL) return false;

    int key = getKey(d);

    if (keyExists(key))
    {
        std::cout << "Элемент с ключом " << key << " уже существует!" << std::endl;
        char choice = getValidChoice("Заменить существующий элемент? (y/n): ");

        if (choice == 'y' || choice == 'Y')
        {
            void* oldElement = replaceElement(key, d);
            return (oldElement != NULL);
        }
        else
        {
            std::cout << "Вставка отменена." << std::endl;
            return false;
        }
    }

    return insert(d);
}

bool Object::insert(void* d)
{
    if (d == NULL) return false;

    int key = getKey(d);
    bool inserted = false;
    bool collisionDetected = false;
    int attempts = 0;

    for (int i = 0, j = HashFunction(key, size, 0);
        i < size && !inserted;
        i++, j = Next_hash(j, size, i))
    {
        attempts++;

        if (data[j] == NULL || data[j] == DEL)
        {
            data[j] = d;
            N++;
            inserted = true;
            loadFactor = (double)N / size;

            if (attempts > 1)
            {
                collisionCount++;
                std::cout << "Коллизия разрешена на попытке " << attempts << std::endl;
            }
        }
        else
        {
            if (!collisionDetected)
            {
                std::cout << "Коллизия: позиция " << j
                    << " занята (h(" << key << ") = " << j << ")" << std::endl;
                collisionDetected = true;
            }
        }
    }

    if (!inserted)
    {
        int freeSlot = findFreeSlot();
        if (freeSlot >= 0)
        {
            data[freeSlot] = d;
            N++;
            inserted = true;
            loadFactor = (double)N / size;
            collisionCount++;
            std::cout << "Элемент вставлен в свободную ячейку [" << freeSlot
                << "] из-за невозможности размещения по хеш-функции." << std::endl;
        }
    }

    if (!inserted)
    {
        std::cout << "Ошибка: Не удалось вставить элемент с ключом "
            << key << " - таблица заполнена!" << std::endl;
    }

    return inserted;
}

int Object::searchInd(int key)
{
    if (N == 0) return -1;

    
    for (int i = 0, j = HashFunction(key, size, 0);
        i < size && data[j] != NULL;
        i++, j = Next_hash(j, size, i))
    {
        if (data[j] != DEL && getKey(data[j]) == key)
        {
            return j;
        }
    }


    for (int i = 0; i < size; i++)
    {
        if (data[i] != NULL && data[i] != DEL && getKey(data[i]) == key)
        {
            return i;
        }
    }

    return -1;
}

void* Object::search(int key)
{
    int index = searchInd(key);
    return (index >= 0) ? data[index] : NULL;
}

void* Object::deleteByKey(int key)
{
    int index = searchInd(key);
    if (index >= 0)
    {
        void* deletedElement = data[index];
        data[index] = DEL;
        N--;
        loadFactor = (double)N / size;
        std::cout << "Элемент с ключом " << key << " удален." << std::endl;
        return deletedElement;
    }
    std::cout << "Элемент с ключом " << key << " не найден." << std::endl;
    return NULL;
}

bool Object::deleteByValue(void* d)
{
    if (d == NULL) return false;
    return (deleteByKey(getKey(d)) != NULL);
}

void Object::scan(void(*f)(void*))
{
    std::cout << "\n=== Содержимое хеш-таблицы ===" << std::endl;
    std::cout << "Размер: " << size << ", Элементов: " << N
        << ", Коэффициент загрузки: " << std::fixed
        << std::setprecision(2) << loadFactor << std::endl;
    std::cout << "Общее количество коллизий: " << collisionCount << std::endl;

    for (int i = 0; i < size; i++)
    {
        std::cout << "[" << std::setw(2) << i << "] ";
        if (data[i] == NULL)
            std::cout << "пусто" << std::endl;
        else if (data[i] == DEL)
            std::cout << "удален" << std::endl;
        else
        {
            
            int expectedPos = HashFunction(getKey(data[i]), size, 0);
            if (expectedPos != i)
            {
                std::cout << "(коллизия) ";
            }
            f(data[i]);
        }
    }
    std::cout << "================================\n" << std::endl;
}

void Object::printStatistics()
{
    std::cout << "\n=== Статистика хеш-таблицы ===" << std::endl;
    std::cout << "Текущий размер: " << size << std::endl;
    std::cout << "Количество элементов: " << N << std::endl;
    std::cout << "Коэффициент загрузки: " << std::fixed
        << std::setprecision(2) << (double)N / size * 100 << "%" << std::endl;
    std::cout << "Общее количество коллизий: " << collisionCount << std::endl;

    
    int elementsInCorrectPosition = 0;
    int elementsWithCollisions = 0;

    for (int i = 0; i < size; i++)
    {
        if (data[i] != NULL && data[i] != DEL)
        {
            int expectedPos = HashFunction(getKey(data[i]), size, 0);
            if (expectedPos == i)
            {
                elementsInCorrectPosition++;
            }
            else
            {
                elementsWithCollisions++;
            }
        }
    }

    std::cout << "Элементов в правильной позиции: " << elementsInCorrectPosition << std::endl;
    std::cout << "Элементов смещенных из-за коллизий: " << elementsWithCollisions << std::endl;
    std::cout << "===============================\n" << std::endl;
}


bool isValidInteger(const std::string& str)
{
    if (str.empty()) return false;

    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') start = 1;

    for (size_t i = start; i < str.length(); i++)
    {
        if (!std::isdigit(str[i])) return false;
    }
    return true;
}

int getValidInteger(const std::string& prompt)
{
    std::string input;
    int value;

    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (isValidInteger(input))
        {
            std::stringstream ss(input);
            ss >> value;
            return value;
        }
        std::cout << "Ошибка: Введите корректное целое число!" << std::endl;
    }
}

std::string getValidString(const std::string& prompt)
{
    std::string input;

    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (!input.empty())
        {
            return input;
        }
        std::cout << "Ошибка: Строка не может быть пустой!" << std::endl;
    }
}

char getValidChoice(const std::string& prompt)
{
    std::string input;

    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input.length() == 1 && (input[0] == 'y' || input[0] == 'Y' ||
            input[0] == 'n' || input[0] == 'N'))
        {
            return input[0];
        }
        std::cout << "Ошибка: Введите 'y' или 'n'!" << std::endl;
    }
}
