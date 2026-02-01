#include<iostream>
#include<string>
#include"stack.h"
using namespace std;

int main()
{
	setlocale(LC_ALL, "rus");
	int choice;
	stack* Mystack = new stack;
	Mystack = NULL;
	cout << "1 - Добавление в стек\n";
	cout << "2 - Удаление из стека\n";
	cout << "3 - Показать элементы стека\n";
	cout << "4 - Записать в файл\n";
	cout << "5 - Прочитать из файла элементы стека\n";
	cout << "6 - Очистить стек\n";
	cout << "7 - Удаление кратных 3\n";
	cout << "8 - Выход\n";


	cin >> choice;
	cin.ignore();
	while(choice != 8){
		switch (choice)
		{
		case 1:
		{
			string chislo;
			while(true){
				cout << "Введите число = ";
				getline(cin, chislo);bool flag = true;
				for (char ch:chislo)
				{
					if (!isdigit(ch) && ch != '-')
					{
						flag = false;
						break;
					}
				}
				if (flag)
				{
					try
					{
					push(stoi(chislo), Mystack);
					}
					catch (const std::invalid_argument&) {
						cout << "Неверное число\n";
						continue;
					}
					catch (const std::out_of_range&) {
						cout << "Слишком большое число\n";
						continue;
					}
					break;
				}
				else
					cout << "Неверный ввод\n";
			}
			break;
		}
		case 2:
		{
			cout << pop(Mystack) << '\n';
			break;
		}
		case 3:
		{
			show(Mystack);
			cout << '\n';
			break;
		}
		case 4:
		{
			to_file(Mystack);
			break;
		}
		case 5:
		{
			clear(Mystack);
			from_file(Mystack);
			break;
		}
		case 6:
		{
			clear(Mystack);
			cout << "Стек очищен\n";
			break;
		}
		case 7: {
			remove_multiples_of_3(Mystack);
			break;
		}
		case 8: {
			return 0;
		}
		default:
			break;
		}
		cout << "1 - Добавление в стек\n";
		cout << "2 - Удаление из стека\n";
		cout << "3 - Показать элементы стека\n";
		cout << "4 - Записать в файл\n";
		cout << "5 - Прочитать из файла элементы стека\n";
		cout << "6 - Очистить стек\n";
		cout << "7 - Удаление кратных 3\n";
		cout << "8 - Выход\n";
		cin >> choice;
		cin.ignore();
	}
	return 0;

}		