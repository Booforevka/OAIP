#include <iostream>
#include<sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include"Windows.h"

using namespace std;
bool Findvisokosnyear(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || ((year % 100 == 0) && (year % 400 == 0)))
        return true;
    return false;
}

enum MenuOption { ADD = 1, DELETEITEM, SEARCH, DISPLAY, EXPIRED, EXIT };
bool isRussianUpper(char ch) {
    return (ch >= -64 && ch <= -33);
}
bool isRussianLetter(char ch) {
    return (ch >= -64 && ch <= -1);
}
bool isEnglishLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}
bool isLetter(char ch) {
    return isRussianLetter(ch) || isEnglishLetter(ch);
}
struct Date {
    unsigned int day : 5;
    unsigned int month : 4; 
    unsigned int year : 12; 
};


struct PawnItem {
    string clientSurname;
    string itemName;
    double estimatedValue;
    double loanAmount;
    Date depositDate;
    int storagePeriod; 
};

vector<PawnItem> pawnshop; 

Date inputDate() {
    Date date;
    unsigned int day, month, year;

    
    const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    do {
        cout << "Введите год (2000-4095): ";
        cin >> year;
    } while (year < 2000 || year > 4095);

    do {
        cout << "Введите месяц (1-12): ";
        cin >> month;
    } while (month < 1 || month > 12);

    int maxDays = daysInMonth[month - 1]; 

    
    if (month == 2 && Findvisokosnyear(year)) {
        maxDays = 29;
    }

    do {
        cout << "Введите день (1-" << maxDays << "): ";
        cin >> day;
    } while (day < 1 || day > maxDays);

    
    date.day = day;
    date.month = month;
    date.year = year;

    return date;
}
int safeInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) { 
            cin.clear();  
            cin.ignore(); 
            cout << "Ошибка! Введите только число.\n";
        }
        else {
            cin.ignore(); 
            return value;
        }
    }
}
string inputSurname() {
    string surname;
    while (true) {
        cout << "Введите фамилию (одно слово или с дефисом, первая буква заглавная, остальные маленькие): ";
        getline(cin, surname);

        if (surname.empty()) {
            cout << "Ошибка! Фамилия не может быть пустой.\n";
            continue;
        }

        // Проверяем, что первая буква заглавная
        if (!isRussianUpper(surname[0]) && !isupper(surname[0])) {
            cout << "Ошибка! Фамилия должна начинаться с заглавной буквы.\n";
            continue;
        }

        // Фамилия не должна заканчиваться на дефис
        if (surname.back() == '-') {
            cout << "Ошибка! Фамилия не может заканчиваться на дефис.\n";
            continue;
        }

        bool valid = true;
        int dashCount = 0;

        for (size_t i = 1; i < surname.length(); i++) {
            if (surname[i] == '-') {
                dashCount++;
                if (dashCount > 1) { // Допускается только один дефис
                    valid = false;
                    break;
                }
                continue;
            }

            if (!isLetter(surname[i])) {
                valid = false;
                break;
            }

            // Проверяем, что после дефиса заглавная буква
            if (surname[i - 1] == '-') {
                if (!isRussianUpper(surname[i]) && !isupper(surname[i])) {
                    valid = false;
                    break;
                }
            }
            // Проверяем, что все остальные буквы маленькие
            else {
                if (isRussianUpper(surname[i]) || isupper(surname[i])) {
                    valid = false;
                    break;
                }
            }
        }

        if (!valid) {
            cout << "Ошибка! Фамилия должна начинаться с заглавной буквы, после дефиса тоже заглавная, остальные буквы маленькие.\n";
            continue;
        }

        break;
    }
    return surname;
}

double doublesafeInput(const string& prompt) {
    double value;
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);  // Считываем всю строку

        stringstream ss(input);
        if (ss >> value && ss.eof()) {  // Проверяем, что число корректное и в потоке больше ничего нет
            return value;
        }

        cout << "Ошибка! Введите корректное число.\n";
    }
}

string inputProductName() {
    string product;
    while (true) {
        cout << "Введите название товара: ";
        getline(cin, product);
        if (product.empty()) {
            cout << "Ошибка! Название товара не может быть пустым.\n";
            continue;
        }
        break;
    }
    return product;
}
void addItem() {
    PawnItem item;
    cin.ignore();
    item.clientSurname = inputSurname();
    item.itemName = inputProductName();
    item.estimatedValue = doublesafeInput("Введите оценочную стоимость: ");
    item.loanAmount = doublesafeInput("Введите сумму займа: ");

    
    cout << "Введите дату сдачи:\n";
    item.depositDate = inputDate();

    
    item.storagePeriod = safeInput("Введите срок хранения (в месяцах): ");

    pawnshop.push_back(item);
    cout << "Товар добавлен!\n";
}

void displayItems() {
    cout << "\nСписок товаров:\n";
    cout << left << setw(15) << "Фамилия" << setw(15) << "Товар" << setw(10) << "Оценка"
        << setw(10) << "Залог" << "Дата сдачи" << setw(10) << "Срок" << endl;
    for (const auto& item : pawnshop) {
        cout << left << setw(15) << item.clientSurname << setw(15) << item.itemName
            << setw(10) << item.estimatedValue << setw(10) << item.loanAmount
            << item.depositDate.day << "." << item.depositDate.month << "." << item.depositDate.year << " "
            << setw(10) << item.storagePeriod << "мес." << endl;
    }
}


void deleteItem() {
    bool find = false;
    string surname;
    cout << "Введите фамилию клиента для удаления: ";
    cin >> surname;

    for (auto it = pawnshop.begin(); it != pawnshop.end(); ) {
        if (it->clientSurname == surname) {
            it = pawnshop.erase(it); // Обновляем итератор после удаления
            find = true;
        }
        else {
            ++it; // Только если не удаляем, двигаем итератор вперед
        }
    }

    if (find)
        cout << "Товар удален!\n";
    else
        cout << "Товар не найден!\n";
}


void searchItem() {
    string surname;
    bool flag = false;
    cout << "Введите фамилию клиента для поиска: "; cin >> surname;
    for (const auto& item : pawnshop) {
        if (item.clientSurname == surname) {
            flag = true;
            cout << "Найден товар: " << item.itemName << " (Оценка: " << item.estimatedValue << ")\n";
        }
    }
    if(!flag)cout << "Товар не найден!\n";
}


void expiredItems() {
    cout << "\nТовары с истекшим сроком хранения:\n";
    int currentYear, currentMonth;

    
    do {
        cout << "Введите текущий месяц (1-12): ";
        cin >> currentMonth;
    } while (currentMonth < 1 || currentMonth > 12);

    do {
        cout << "Введите текущий год (2000-4095): ";
        cin >> currentYear;
    } while (currentYear < 2000 || currentYear > 4095);

    bool hasExpiredItems = false;

    for (const auto& item : pawnshop) {
        int expirationYear = item.depositDate.year;
        int expirationMonth = item.depositDate.month + item.storagePeriod;

        
        while (expirationMonth > 12) {
            expirationMonth -= 12;
            expirationYear++;
        }

        
        if (expirationYear < currentYear || (expirationYear == currentYear && expirationMonth <= currentMonth)) {
            cout << item.clientSurname << " - " << item.itemName << " (Срок истек)\n";
            hasExpiredItems = true;
        }
    }

    if (!hasExpiredItems) {
        cout << "Нет товаров с истекшим сроком хранения.\n";
    }
}


void menu() {
    int choice;
    do {
        cout << "\n1. Добавить товар\n";
        cout << "2. Удалить товар\n";
        cout << "3. Поиск товара\n";
        cout << "4. Вывести все товары\n";
        cout << "5. Показать товары с истекшим сроком хранения\n";
        cout << "6. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case ADD: addItem(); break;
        case DELETEITEM: deleteItem(); break;
        case SEARCH: searchItem(); break;
        case DISPLAY: displayItems(); break;
        case EXPIRED: expiredItems(); break;
        case EXIT: cout << "Выход из программы...\n"; break;
        default: cout << "Неверный ввод! Попробуйте снова.\n";
        }
    } while (choice != EXIT);
}

int main() {
        setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    menu();
    return 0;
}
