#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>
#include <limits> 
using namespace std;

struct charlist {
    char charexample;
    charlist* next;
};


void addElement(charlist*& head, char ch) {
    charlist* newNode = new charlist{ ch, nullptr };
    if (!head) {
        head = newNode;
    }
    else {
        charlist* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newNode;
    }
}


bool deleteElement(charlist*& head, char ch) {
    charlist* current = head;
    charlist* prev = nullptr;

    while (current) {
        if (current->charexample == ch) {
            if (prev) {
                prev->next = current->next;
            }
        else {
                head = current->next;
            }
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}


void searchElement(charlist* head, char ch) {
    charlist* current = head;
    charlist* prev = nullptr;
    bool found = false;

    while (current) {
        if (current->charexample == ch) {
            found = true;
            cout << "Символ найден: " << current->charexample << '\n';
            if (prev) {
                cout << "Предыдущий символ: " << prev->charexample << '\n';
            }
            else {
                cout << "Это первый символ в списке, предыдущего нет.\n";
            }
        }
        prev = current;
        current = current->next;
    }

    if (!found) {
        cout << "Символ не найден в списке.\n";
    }
}


void printList(charlist* head) {
    if (!head) {
        cout << "Список пуст.\n";
        return;
    }

    charlist* current = head;
    while (current) {
        cout << current->charexample << " ";
        current = current->next;
    }
    cout << endl;
}


bool writeFile(charlist* head, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл для записи.\n";
        return false;
    }

    charlist* current = head;
    while (current) {
        file << current->charexample << " ";
        current = current->next;
    }

    file.close();
    cout << "Список успешно записан в файл '" << filename << "'.\n";
    return true;
}


bool readFile(charlist*& head, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: файл '" << filename << "' не найден или не может быть открыт.\n";
        return false;
    }

    
    if (file.peek() == ifstream::traits_type::eof()) {
        cout << "Файл '" << filename << "' пуст.\n";
        file.close();
        return false;
    }

    while (head) {
        charlist* temp = head;
        head = head->next;
        delete temp;
    }

    char ch;
    bool hasData = false;
    while (file >> ch) {
        addElement(head, ch);
        hasData = true;
    }

    file.close();

    if (!hasData) {
        cout << "В файле нет корректных данных для чтения.\n";
        return false;
    }

    cout << "Список успешно загружен из файла '" << filename << "'.\n";
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");

    charlist* plist = nullptr;
    string filename = "list.txt";

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Добавить элемент\n";
        cout << "2. Удалить элемент\n";
        cout << "3. Найти элемент\n";
        cout << "4. Вывести список\n";
        cout << "5. Записать список в файл\n";
        cout << "6. Считать список из файла\n";
        cout << "7. Выйти\n";
        cout << "Выберите действие: ";

        int choice;
        cin >> choice;

       
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout << "Некорректный ввод. Пожалуйста, введите число от 1 до 7.\n";
            continue;
        }

        string input;
        char ch;
        switch (choice) {
        case 1:
            cout << "Введите символ для добавления: ";
            cin >> input;
            if (input.empty()) {
                cout << "Ошибка: пустой ввод.\n";
                break;
            }
            ch = input[0];
            addElement(plist, ch);
            cout << "Символ '" << ch << "' добавлен в список.\n";
            break;

        case 2:
            if (!plist) {
                cout << "Список пуст. Нечего удалять.\n";
                break;
            }
            cout << "Введите символ для удаления: ";
            cin >> input;
            ch = input[0];
            if (deleteElement(plist, ch)) {
                cout << "Символ '" << ch << "' удален из списка.\n";
            }
            else {
                cout << "Символ '" << ch << "' не найден в списке.\n";
            }
            break;

        case 3:
            if (!plist) {
                cout << "Список пуст. Нечего искать.\n";
                break;
            }
            cout << "Введите символ для поиска: ";
            cin >> input;
            ch = input[0];
            searchElement(plist, ch);
            break;

        case 4:
            printList(plist);
            break;

        case 5:
            if (!plist) {
                cout << "Список пуст. Нечего записывать в файл.\n";
                break;
            }
            writeFile(plist, filename);
            break;

        case 6:
            if (readFile(plist, filename)) {
                printList(plist);
            }
            break;

        case 7:
            // Освобождение памяти перед выходом
            while (plist) {
                charlist* temp = plist;
                plist = plist->next;
                delete temp;
            }
            cout << "Выход из программы.\n";
            return 0;

        default:
            cout << "Некорректный выбор. Пожалуйста, введите число от 1 до 7.\n";
        }

        cin.ignore();
    }

    return 0;
}