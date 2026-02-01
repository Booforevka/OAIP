#define MYQUEUE1_EQE  0x0000
#include<iostream>
#include<string>
#include"Windows.h"
using namespace std;
#include"MyQueue.h"




int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251); 
    setlocale(LC_ALL, "rus");
    Queue qAll = createQueue(0), q1 = createQueue(0), q2 = createQueue(0);
    char choice = '0';

    while (choice != '7') {  
        cout << "\nМеню:\n"
            << "1. Создать очереди\n"
            << "2. Ввести символ в общую очередь\n"
            << "3. Распределить символы из общей очереди\n"
            << "4. Вывести очереди\n"
            << "5. Удалить элемент из общей очереди\n"
            << "6. Очистить все очереди\n"  
            << "7. Выход\n"                  
            << "Ваш выбор: ";
        cin >> choice;
        cin.ignore(cin.rdbuf()->in_avail());

        switch (choice)
        {
        case '1': {
            cout << "\nВведите размер общей очереди = ";
            string n;
            getline(cin, n);
            bool flag = TRUE;

            
            for (size_t i = 0; i < n.length(); i++) {
                if (!isdigit(n[i])) {
                    flag = FALSE;
                    break;
                }
            }

            if (flag && !n.empty()) {
                int size = stoi(n);
                if (size <= 0) {
                    cout << "\nРазмер очереди должен быть положительным числом\n";
                    break;
                }

                
                cleanupQueue(qAll);
                cleanupQueue(q1);
                cleanupQueue(q2);

                qAll = createQueue(size);
                q1 = createQueue(size);   
                q2 = createQueue(size);   

                cout << "Очереди успешно созданы с размером " << size << endl;
            }
            else {
                cout << "\nНеправильно введённое число\n";
            }
            break;
        }
        case '2': {
            
            if (qAll.Size <= 1) {
                cout << "Сначала создайте очереди (пункт 1)!" << endl;
                break;
            }

            char ch;
            cout << "\nВведите символ для общей очереди: ";
            cin >> ch;
            cin.ignore(cin.rdbuf()->in_avail()); 

            
            char* pAll = new char(ch);
            if (!enQueue(qAll, pAll)) {
                cout << "Общая очередь переполнена! Символ не добавлен.\n";
                delete pAll;
            }
            else {
                cout << "Символ '" << ch << "' добавлен в общую очередь.\n";
            }
            break;
        }
        case '3': {
            
            if (qAll.Size <= 1 || q1.Size <= 1 || q2.Size <= 1) {
                cout << "Сначала создайте очереди (пункт 1)!" << endl;
                break;
            }

            if (qAll.isEmpty()) {
                cout << "Общая очередь пуста. Нечего распределять." << endl;
                break;
            }

            distributeSymbols(qAll, q1, q2);
            break;
        }
        case '4': {
            
            if (qAll.Size <= 1 || q1.Size <= 1 || q2.Size <= 1) {
                cout << "Сначала создайте очереди (пункт 1)!" << endl;
                break;
            }

            cout << "Общая очередь: ";
            printQueue(qAll);
            cout << "\nОчередь 1 (преобразованные строчные): ";
            printQueue(q1);
            cout << "Очередь 2 (преобразованные прописные): ";
            printQueue(q2);
            break;
        }
        case '5': {
            
            if (qAll.Size <= 1) {
                cout << "Сначала создайте очереди (пункт 1)!" << endl;
                break;
            }

            char* removed = (char*)delQueue(qAll);
            if (removed != nullptr) {
                cout << "Удалено из общей очереди: " << *removed << endl;
                delete removed; 
            }
            else {
                cout << "Общая очередь пуста.\n";
            }
            break;
        }
        case '6': {
            
            if (qAll.Size <= 1 || q1.Size <= 1 || q2.Size <= 1) {
                cout << "Сначала создайте очереди (пункт 1)!" << endl;
                break;
            }

            clearAllQueues(qAll, q1, q2);
            break;
        }
        case '7': {  
            cout << "Освобождение памяти...\n";

            while (!qAll.isEmpty()) {
                char* element = (char*)delQueue(qAll);
                if (element != nullptr) {
                    delete element;
                }
            }

            while (!q1.isEmpty()) {
                char* element = (char*)delQueue(q1);
                if (element != nullptr) {
                    delete element;
                }
            }

            while (!q2.isEmpty()) {
                char* element = (char*)delQueue(q2);
                if (element != nullptr) {
                    delete element;
                }
            }

            releaseQueue(qAll);
            releaseQueue(q1);
            releaseQueue(q2);

            cout << "Завершение...\n";
            break;
        }
        default:
            cout << "Неверный выбор. Пожалуйста, выберите пункт от 1 до 7.\n"; 
            break;
        }
    }

    return 0;
}