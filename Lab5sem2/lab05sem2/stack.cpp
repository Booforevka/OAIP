#include<iostream>
#include<fstream>
#include<string>
#include <sstream>
#include"stack.h"
using namespace std;

void push(int indata,stack*& Example)
{
	stack* e = new stack;
	e->data = indata;
	e->next = Example;
	Example = e;
}
int pop(stack*& Example)
{
	if (Example == NULL)
	{
		cout << "Стек пуст\n";
		return NULL;
	}
	else
	{
	stack* e;
	int x = Example->data;
	e = Example;
	if (Example)
	{
		Example = Example->next;
	}
	delete e;
	return x;
	}
}
void show(stack*& exam)
{
	stack* e = exam;
	if (e == NULL)
	{
		cout << "Стек пуст!" << endl;
		return;
	}
	while (e)
	{
		cout << e->data << " ";
		e=e->next;
	}
}
void to_file(stack*& Mystack)
{
	ofstream fout("File.txt");
	stack* e = Mystack;
	if (e == NULL)
	{
		cout << "Стек пуст!" << endl;
		return;
	}
	while (e)
	{
		fout << e->data << ' ';
		e = e->next;
	}
}
void from_file(stack*& Mystack)
{
	ifstream fin("File.txt");
	if (!fin)
	{
		cerr << "Ошибка открытия файла\n";
		return;
	}

	string line;
	while (getline(fin, line)) // читаем построчно
	{
		istringstream iss(line); // создаем поток из строки
		string ex;
		while (iss >> ex) // читаем по словам (разделителям — пробелам, табам и т.д.)
		{
			try {
				size_t pos;
				int val = stoi(ex, &pos);
				if (pos == ex.length()) {
					push(val, Mystack);
				}
			}
			catch (const std::invalid_argument&) {
				cout << "Неверное число: " << ex << '\n';
				continue;
			}
			catch (const std::out_of_range&) {
				cout << "Слишком большое число: " << ex << '\n';
				continue;
			}
		}
	}
}
void clear(stack*& Mystack)
{
	while (Mystack)
	{
		pop(Mystack);
	}
}
void remove_multiples_of_3(stack*& Mystack)
{
	stack* temp = NULL;


	while (Mystack)
	{
		int val = pop(Mystack);
		if (val % 3 != 0 || val == 0)
		{
			push(val, temp);
		}
	}


	while (temp)
	{
		push(pop(temp), Mystack);
	}
}