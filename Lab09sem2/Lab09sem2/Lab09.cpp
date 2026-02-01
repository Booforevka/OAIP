#include <iostream>
#include <fstream>
#include <cctype>
#include <cstring>
#include "Windows.h"
using namespace std;
const unsigned int NAME_SIZE = 30;
const unsigned int CITY_SIZE = 20;

struct Address
{
    char name[NAME_SIZE];
    char city[CITY_SIZE];
    Address* next;
    Address* prev;
};


bool isValidString(const char* str) {
    if (str == nullptr || str[0] == '\0') {
        return false;
    }

    
    if (!isupper(static_cast<unsigned char>(str[0]))) {
        return false;
    }

    int len = strlen(str);

    
    if (str[len - 1] == '-') {
        return false;
    }

    for (int i = 0; i < len; i++) {
        
        if (isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }

        
        if (str[i] == '-' && i + 1 < len) {
            if (!isupper(static_cast<unsigned char>(str[i + 1]))) {
                return false;
            }
        }
    }

    return true;
}


void getValidInput(char* buffer, size_t size, const char* fieldName) {
    bool valid = false;
    do {
        cout << "Введите " << fieldName << ": ";
        cin.getline(buffer, size - 1, '\n');
        cin.ignore(cin.rdbuf()->in_avail());
        cin.clear();

        if (buffer[0] == '\0') {
            cout << "Ошибка: " << fieldName << " не может быть пустым." << endl;
            continue;
        }

        // Проверка первой буквы на заглавную
        if (!isupper(static_cast<unsigned char>(buffer[0]))) {
            cout << "Ошибка: " << fieldName << " должен начинаться с заглавной буквы." << endl;
            continue;
        }

        bool hasDigit = false;
        bool invalidHyphen = false;
        bool hyphenNotFollowedByUppercase = false;
        bool invalidUppercase = false; 
        int len = strlen(buffer);

        if (buffer[len - 1] == '-') {
            invalidHyphen = true;
        }

        for (int i = 0; i < len; i++) {
            
            if (isdigit(static_cast<unsigned char>(buffer[i]))) {
                hasDigit = true;
                break;
            }

            
            if (i > 0 && buffer[i - 1] != '-' && isupper(static_cast<unsigned char>(buffer[i]))) {
                invalidUppercase = true;
                break;
            }

            
            if (buffer[i] == '-' && i + 1 < len) {
                if (!isupper(static_cast<unsigned char>(buffer[i + 1]))) {
                    hyphenNotFollowedByUppercase = true;
                    break;
                }
            }
        }

        if (hasDigit) {
            cout << "Ошибка: " << fieldName << " не должен содержать цифры." << endl;
        }
        else if (invalidHyphen) {
            cout << "Ошибка: " << fieldName << " не может заканчиваться тире." << endl;
        }
        else if (hyphenNotFollowedByUppercase) {
            cout << "Ошибка: После тире должна идти заглавная буква." << endl;
        }
        else if (invalidUppercase) {
            cout << "Ошибка: Заглавные буквы могут быть только в начале и после тире." << endl;
        }
        else {
            valid = true;
        }
    } while (!valid);
}

char menu() {
    char choice;
    cout << endl;
    cout << "1. Ввод имени" << endl;
    cout << "2. Удаление имени" << endl;
    cout << "3. Вывод на экран" << endl;
    cout << "4. Поиск" << endl;
    cout << "5. Вывод в файл" << endl;
    cout << "6. Ввод из файла" << endl;
    cout << "7. Замена i элемента" << endl;
    cout << "8. Выход" << endl;
    cout << endl;

    do {
        cout << "Ваш выбор (1-8): ";
        cin >> choice;
        cin.ignore(cin.rdbuf()->in_avail());  
        cout << endl;
    } while (choice < '1' || choice > '8');

    return choice;
}

void insert(Address* e, Address** phead, Address** plast)
{
    Address* p = *plast;
    if (*plast == NULL)
    {
        e->next = NULL;
        e->prev = NULL;
        *plast = e;
        *phead = e;
        return;
    }
    else
    {
        p->next = e;
        e->next = NULL;
        e->prev = p;
        *plast = e;
    }
}

Address* setElement()
{
    Address* temp = new Address();
    if (!temp)
    {
        cerr << "Ошибка выделения памяти";
        return NULL;
    }

    getValidInput(temp->name, NAME_SIZE, "имя");
    getValidInput(temp->city, CITY_SIZE, "город");

    temp->next = NULL;
    temp->prev = NULL;
    return temp;
}

void outputList(Address** phead, Address** plast)
{
    if (*phead == NULL) {
        cout << "Список пуст." << endl;
        return;
    }

    struct Address* t = *phead;
    int count = 0;
    while (t)
    {
        cout << ++count << ". " << t->name << ' ' << t->city << endl;
        t = t->next;
    }
    cout << "" << endl;
}

void find(char name[NAME_SIZE], Address** phead)
{
    if (*phead == NULL) {
        cout << "Список пуст." << endl;
        return;
    }

    Address* t = *phead;
    bool found = false;

    while (t)
    {
        if (!strcmp(name, t->name)) {
            found = true;
            cout << "Найдено: " << t->name << ' ' << t->city << endl;
        }
        t = t->next;
    }

    if (!found)
        cerr << "Имя не найдено" << endl;
}

void delet(char name[NAME_SIZE], Address** phead, Address** plast)
{
    if (*phead == NULL) {
        cout << "Список пуст." << endl;
        return;
    }

    Address* t = *phead;
    bool found = false;

    while (t != NULL)
    {
        if (strcmp(name, t->name) == 0)
        {
            found = true;
            Address* toDelete = t;
            t = t->next;
            
            if (toDelete == *phead)
            {
                *phead = toDelete->next;
                if (*phead)
                    (*phead)->prev = NULL;
                else
                    *plast = NULL;
            }
            else
            {
                toDelete->prev->next = toDelete->next;
                if (toDelete != *plast)
                    toDelete->next->prev = toDelete->prev;
                else
                    *plast = toDelete->prev;
            }

            delete toDelete;
        }
        else
        {
            t = t->next;
        }
    }

    if (found)
        cout << "Все элементы с именем \"" << name << "\" удалены." << endl;
    else
        cerr << "Имя \"" << name << "\" не найдено." << endl;
}


void writeToFile(Address** phead);
void readFromFile(Address** phead, Address** plast);

void changeX(Address** phead, Address** plast, int i)
{
    if (*phead == NULL) {
        cout << "Список пуст. Нечего заменять.\n";
        return;
    }

    if (i <= 0) {
        cout << "Индекс должен быть положительным числом.\n";
        return;
    }

    Address* t = *phead;
    int currentPosition = 1;

    while (t && currentPosition < i) {
        t = t->next;
        currentPosition++;
    }

    if (!t) {
        cout << "Элемента с индексом " << i << " не существует.\n";
        return;
    }

    getValidInput(t->name, NAME_SIZE, "имя");
    getValidInput(t->city, CITY_SIZE, "город");

    cout << "Элемент " << i << " успешно заменен.\n";
}

int main(void)
{
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    Address* head = NULL;
    Address* last = NULL;
    setlocale(LC_CTYPE, "Rus");
    while (true)
    {
        switch (menu())
        {
        case '1':  insert(setElement(), &head, &last);
            break;
        case '2': {
            if (head == NULL) {
                cout << "Список пуст. Нечего удалять." << endl;
                break;
            }
            char dname[NAME_SIZE];
            cout << "Введите имя: ";
            cin.getline(dname, NAME_SIZE - 1, '\n');
            cin.ignore(cin.rdbuf()->in_avail());
            cin.sync();
            delet(dname, &head, &last);
        }
              break;
        case '3':  outputList(&head, &last);
            break;
        case '4': {
            if (head == NULL) {
                cout << "Список пуст. Нечего искать." << endl;
                break;
            }
            char fname[NAME_SIZE];
            cout << "Введите имя: ";
            cin.getline(fname, NAME_SIZE - 1, '\n');
            cin.ignore(cin.rdbuf()->in_avail());
            cin.sync();
            find(fname, &head);
        }
              break;
        case '5': writeToFile(&head); break;
        case '6': readFromFile(&head, &last); break;
        case '7': {
            int index;
            cout << "Введите номер элемента для замены: ";
            if (!(cin >> index)) {
                cin.clear();
                cin.ignore();
                cout << "Ошибка ввода. Нужно ввести число.\n";
            }
            else {
                cin.ignore();
                changeX(&head, &last, index);
            }
            break;
        }
        case '8':  exit(0);
        default: exit(1);
        }
    }
    return 0;
}

void writeToFile(Address** phead)
{
    if (*phead == NULL) {
        cout << "Список пуст. Нечего записывать в файл." << endl;
        return;
    }

    struct Address* t = *phead;
    FILE* fp;
    errno_t err = fopen_s(&fp, "list", "wb");
    if (err)
    {
        cerr << "Файл не открывается" << endl;
        exit(1);
    }

    int count = 0;
    int skipped = 0;
    cout << "Сохранение в файл" << endl;
    while (t)
    {
        
        if (isValidString(t->name) && isValidString(t->city)) {
            fwrite(t, sizeof(struct Address), 1, fp);
            count++;
        }
        else {
            cout << "Пропущена запись с некорректными данными: " << t->name << " " << t->city << endl;
            skipped++;
        }
        t = t->next;
    }

    fclose(fp);
    cout << "Записано " << count << " записей в файл. Пропущено " << skipped << " записей с ошибками." << endl;
}

void readFromFile(Address** phead, Address** plast)
{
    struct Address* t;
    FILE* fp;
    errno_t err = fopen_s(&fp, "list", "rb");
    if (err)
    {
        cerr << "Файл не открывается" << endl;
        exit(1);
    }

    
    while (*phead)
    {
        *plast = (*phead)->next;
        delete* phead;
        *phead = *plast;
    }
    *phead = *plast = NULL;

    cout << "Загрузка из файла" << endl;
    int count = 0;
    int skipped = 0;

    while (!feof(fp))
    {
        t = new Address();
        if (!t)
        {
            cerr << "Ошибка выделения памяти" << endl;
            fclose(fp);
            return;
        }

        if (1 != fread(t, sizeof(struct Address), 1, fp)) {
            delete t;
            break;
        }

        
        if (isValidString(t->name) && isValidString(t->city)) {
            insert(t, phead, plast);
            count++;
        }
        else {
            cout << "Пропущена запись с некорректными данными: " << t->name << " " << t->city << endl;
            delete t;
            skipped++;
        }
    }

    fclose(fp);
    cout << "Загружено " << count << " записей. Пропущено " << skipped << " некорректных записей." << endl;
}