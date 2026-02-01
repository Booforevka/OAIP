#include <iostream>
#include <Windows.h>
using namespace std;

struct Node
{
    double value;
    Node* next; 
};
bool isValidInput()
{
    if (cin.fail())  
    {
        cin.clear();  
        cin.ignore(); 
        cout << "Ошибка! Введите корректное вещественное число.\n";
        return false;
    }
    return true;
}
int main()
{
    SetConsoleCP(1251);  
    setlocale(LC_ALL, "rus");

    Node* head = nullptr;  
    Node* p;
    double num;
    cout << "Введите элементы списка (для окончания ввода введите 0):\n";

    while (true)
    {
        cin >> num;
        if (!isValidInput())  // Если ввод некорректен, продолжаем запрос
            continue;

        if (num == 0) break;  // Выход из цикла при вводе 0

        p = new Node;
        p->value = num;
        p->next = head;  // Добавляем новый элемент в начало списка
        head = p;
    } 

    // Поиск среднего значения положительных элементов
    double sum = 0;
    int count = 0;

    p = head;
    while (p)
    {
        if (p->value > 0)  
        {
            sum += p->value;  
            count++;  
        }
        p = p->next;
    }

    if (count > 0)
    {
        double average = sum / count;
        cout << "Среднее значение положительных элементов: " << average << endl;
    }
    else
    {
        cout << "Нет положительных элементов в списке." << endl;
    }

    // Освобождение памяти
    while (head)
    {
        p = head;
        head = head->next;
        delete p;
    }

    return 0;
}
