#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include<Windows.h>

using namespace std;

union CarType {
    char sedan[20];
    char universal[20];
    char other[20];
};

struct Car {
    string brand;
    string color;
    string serial_number;
    string release_date;
    CarType type;
    string type_str;
    string last_inspection_date;
    string owner;
};

bool is_only_letters(const string& str) {
    if (str.back() == '-') {
        return false;
    }
    for (unsigned char c : str) {
        if (!(isalpha(c) || (c >= 'А' && c <= 'я') || (c == '-') || (c == ' '))) {
            return false; 
        }
    }
    return true;
}

bool is_valid_name(const std::string& str) {
    size_t len = str.length();
    if (len == 0) return false;

    int word_count = 0;
    bool new_word = true;
    bool last_was_hyphen = false;

    for (size_t i = 0; i < len; ++i) {
        char ch = str[i];

        if (new_word) {
            // Первый символ слова должен быть заглавной буквой
            if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'А' && ch <= 'Я')))
                return false;

            new_word = false;
            last_was_hyphen = false;
            word_count++;
        }
        else if (ch == '-') {
            // Дефис разрешен только в фамилии и имени
            if (word_count > 2 || last_was_hyphen || i + 1 >= len)
                return false;

            last_was_hyphen = true;
            new_word = true;  // После дефиса должно следовать новое слово
        }
        else if (ch == ' ') {
            // Пробел означает начало нового слова
            new_word = true;
        }
        else {
            // Проверяем, что это строчная буква
            if (!((ch >= 'a' && ch <= 'z') || (ch >= 'а' && ch <= 'я')))
                return false;

            last_was_hyphen = false;
        }
    }

    // Допускаются только 2 или 3 слова (Фамилия Имя или Фамилия Имя Отчество)
    return (word_count <= 5 && word_count >= 2);
}


bool is_only_digits(const string& str) {
    for (char c : str) {
        if (!isdigit(c)) {
            return false; // Только цифры
        }
    }
    return true;
}
bool is_release_date_valid(const string& release, const string& inspection) {
    int r_day, r_month, r_year, i_day, i_month, i_year;
    sscanf(release.c_str(), "%d.%d.%d", &r_day, &r_month, &r_year);
    sscanf(inspection.c_str(), "%d.%d.%d", &i_day, &i_month, &i_year);

    if (r_year > i_year) return false;
    if (r_year == i_year && r_month > i_month) return false;
    if (r_year == i_year && r_month == i_month && r_day > i_day) return false;

    return true;
}
bool is_valid_date(const string& date) {
    if (date.length() != 10 || date[2] != '.' || date[5] != '.') {
        return false; 
    }

    int day, month, year;
    stringstream ss(date);
    ss >> day;
    ss.ignore(1);
    ss >> month;
    ss.ignore(1);
    ss >> year;

    if (year < 1 || month < 1 || month > 12 || day < 1 || day > 31) return false;

    
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29; 
    }
    return day <= days_in_month[month - 1];
}
bool is_serial_number_unique(const vector<Car>& cars, const string& serial_number) {
    for (const auto& car : cars) {
        if (car.serial_number == serial_number) {
            return false; // Найден дубликат
        }
    }
    return true;
}
// Функция ввода данных
Car input_car(const vector<Car>& cars) {
    Car car;

    cout << "Введите ФИО владельца (с заглавных букв, может содержать тире): ";
    cin.ignore();
    getline(cin, car.owner);
    while (!is_valid_name(car.owner)) {
        cout << "Ошибка! ФИО должно начинаться с заглавных букв, может содержать тире, но не может заканчиваться на тире. Повторите ввод: ";
        getline(cin, car.owner);
    }

    cout << "Введите марку автомобиля (только буквы): ";
    cin.ignore();
    getline(cin, car.brand);    
    while (!is_only_letters(car.brand)) {
        cout << "Ошибка! Марка автомобиля должна содержать только буквы. Повторите ввод: ";
        getline(cin, car.brand);
    }

    cout << "Введите цвет автомобиля (только буквы или с дефисом): ";
    cin.ignore();
    getline(cin, car.color);
    while (!is_only_letters(car.color)) {
        cout << "Ошибка! Цвет должен содержать только буквы или дефис. Повторите ввод: ";
        getline(cin, car.color);
    }

    do {
        cout << "Введите заводской номер (уникальный, только цифры): ";
        cin >> car.serial_number;

        if (!is_only_digits(car.serial_number)) {
            cout << "Ошибка! Введите только цифры.\n";
        }
        else if (!is_serial_number_unique(cars, car.serial_number)) {
            cout << "Ошибка! Такой заводской номер уже существует. Введите другой.\n";
        }
        else {
            break;
        }
    } while (true);


    cout << "Введите дату выпуска (формат DD.MM.YYYY): ";
    cin.ignore();
    cin >> car.release_date;
    while (!is_valid_date(car.release_date)) {
        cout << "Ошибка! Некорректная дата. Повторите ввод (DD.MM.YYYY): ";
        cin >> car.release_date;
    }

    cout << "Введите тип кузова (например, седан, универсал): ";
    cin.ignore();
    cin >> car.type.sedan;
    while (!is_only_letters(car.type.sedan)) {
        cout << "Ошибка! Тип кузова должен содержать только буквы. Повторите ввод: ";
        cin >> car.type.sedan;
    }
    car.type_str = car.type.sedan;

    cout << "Введите дату последнего техосмотра (формат DD.MM.YYYY): ";
    cin.ignore();
    cin >> car.last_inspection_date;
    while (!is_valid_date(car.last_inspection_date) || !is_release_date_valid(car.release_date, car.last_inspection_date)) {
        cout << "Ошибка! Некорректная дата или дата техосмотра позже даты выпуска. Повторите ввод (DD.MM.YYYY): ";
        cin >> car.last_inspection_date;
    }

    return car;
}
void save_to_file(const vector<Car>& cars, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cerr << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    for (const auto& car : cars) {
        file << car.owner << "," << car.brand << "," << car.color << "," << car.serial_number << ","
            << car.release_date << "," << car.type_str << ","
            << car.last_inspection_date << endl;
    }
    file.close();
    cout << "Данные успешно сохранены в файл." << endl;
}


vector<Car> load_from_file(const string& filename) {
    vector<Car> cars;
    ifstream file(filename);
    if (!file) {
        cerr << "Ошибка открытия файла!" << endl;
        return cars;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Car car;

        getline(ss, car.owner,',');
        getline(ss, car.brand, ',');
        getline(ss, car.color, ',');
        getline(ss, car.serial_number, ',');
        getline(ss, car.release_date, ',');
        getline(ss, car.type_str, ',');
        getline(ss, car.last_inspection_date, ',');

        // Проверяем корректность данных
        if (!is_valid_name(car.owner) || !is_only_letters(car.brand) || !is_only_letters(car.color) ||
            !is_only_digits(car.serial_number)||!is_serial_number_unique(cars,car.serial_number) || !is_valid_date(car.release_date) ||
            !is_valid_date(car.last_inspection_date) || !is_release_date_valid(car.release_date, car.last_inspection_date) ||
            !is_only_letters(car.type_str)) {
            cout << "Ошибка в строке: " << line << endl;
            continue;
        }

        // Копируем тип кузова в union
        strcpy(car.type.sedan, car.type_str.c_str());

        // Добавляем автомобиль в вектор
        cars.push_back(car);
    }

    file.close();
    cout << "Данные загружены." << endl;
    return cars;
}



void print_cars(const vector<Car>& cars) {
    for (const auto& car : cars) {
        cout << "Марка: " << car.brand
            << ", Цвет: " << car.color
            << ", Заводской номер: " << car.serial_number
            << ", Дата выпуска: " << car.release_date
            << ", Тип кузова: " << car.type_str
            << ", Дата последнего ТО: " << car.last_inspection_date
            << ", Владелец: " << car.owner << endl;
    }
}

void search_by_owner(const vector<Car>& cars, const string& owner) {
    bool found = false;
    for (const auto& car : cars) {
        if (car.owner == owner) {
            cout << "Марка: " << car.brand
                << ", Цвет: " << car.color
                << ", Заводской номер: " << car.serial_number
                << ", Дата выпуска: " << car.release_date
                << ", Тип кузова: " << car.type_str
                << ", Дата последнего ТО: " << car.last_inspection_date
                << ", Владелец: " << car.owner << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "Транспортные средства с владельцем " << owner << " не найдены." << endl;
    }
}

int main() {
    vector<Car> cars;
    string filename = "cars.txt";
    int choice;
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    do {
        cout << "\n1. Ввод данных\n"
            << "2. Сохранение в файл\n"
            << "3. Чтение из файла\n"
            << "4. Вывод данных\n"
            << "5. Поиск по владельцу\n"
            << "6. Выход\n"
            << "Выберите действие: ";
        
        if (!(cin >> choice)) { 
            cout << "Ошибка! Введите корректное число.\n";
            cin.clear(); 
            cin.ignore(1000, '\n'); 
            continue; 
        }

        switch (choice) {
        case 1:
            cars.push_back(input_car(cars));
            break;
        case 2:
            save_to_file(cars, filename);
            break;
        case 3:
            cars = load_from_file(filename);
            break;
        case 4:
            print_cars(cars);
            break;
        case 5: {
            string owner;
            cout << "Введите ФИО владельца: ";
            cin.ignore();
            getline(cin, owner);
            search_by_owner(cars, owner);
            break;
        }
        case 6:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 6);

    return 0;
}