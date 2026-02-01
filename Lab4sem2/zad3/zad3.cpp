#include <iostream>
#include <Windows.h>
using namespace std;

struct Node
{
    int value;  
    Node* next; 
};


bool isValidInput()
{
    if (cin.fail())  
    {
        cin.clear();  
        cin.ignore();  
        cout << "Ошибка! Введите корректное целое число.\n";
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
    int num;

    cout << "Введите элементы списка (для окончания ввода введите 0):\n";

    
    while (true)
    {
        cin >> num;
        if (!isValidInput())  
            continue;

        if (num == 0) break;  

        p = new Node;
        p->value = num;
        p->next = head;  
        head = p;
    }

    
    int sum = 0;
    bool found = false;

    p = head;
    while (p)
    {
        if (p->value > 0 && p->value % 5 == 0)  
        {
            sum += p->value;  
            found = true;  
        }
        p = p->next;
    }

    if (found)
    {
        cout << "Сумма положительных элементов, кратных 5: " << sum << endl;
    }
    else
    {
        cout << "Нет положительных элементов, кратных 5." << endl;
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

