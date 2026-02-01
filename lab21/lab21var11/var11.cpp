#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<string>
#include<ctime>
#include"Windows.h"
using namespace std;
struct Note
{
	string fullname;
	string birthdate;
	string addres;
	string number;
	string place;
	string placeincompany;
};
ofstream notefileout("Note.txt",ios::app);
ifstream notefilein("Note.txt",ios::in);
Note Book[100];
time_t mytime = time(NULL);
tm* now = localtime(&mytime);
int nyear = now->tm_year + 1900;
int nmonth = now->tm_mon + 1;
int nday = now->tm_mday;
int notescount = 1;
bool Findvisokosnyear(int year)
{
	if ((year % 4 == 0 && year % 100 != 0) || ((year % 100 == 0) && (year % 400 == 0)))
		return true;
	return false;
}
void autopozdr(int notescount,int n)
{
	if (notescount == 1)
	{
		return;
	}
	for (size_t i = n; i < notescount - 1; i++)
	{
	if (Book[i].birthdate == "")
	{
		return;
	}
		if (stoi(Book[i].birthdate) / 1000000 == nday && stoi(Book[i].birthdate) / 10000 % 100 == nmonth)
		{
			cout << Book[i].fullname << " С днём рождения !!!" << endl;
		}
	}
}

void vvodsklavy()
{
	string buff;
	bool flag = false;
		while (!flag)
	{
		printf_s("Введите своё ФИО = ");
		getline(cin, buff);
		if (buff[0] < 'A' && buff[0] >'Z')
		{
			cout << "неправильный ввод\n";
		}
		int count = 0;
		for (size_t i = 1;buff[i] !='\0'; i++)
		{
			flag = true;
			if (buff[i] == ' ')
			{
				count++;
			}
			if (buff[i-1] == ' ' && islower(buff[i]))
			{
				cout << "неправильный ввод\n";
				flag = false;
				break;
			}
			if (isdigit(buff[i]))
			{
				cout << "неправильный ввод\n";
				flag = false;
				break;
			}
			if (count > 2 && count == 0)
			{
				cout << "неправильный ввод\n";
				flag = false;
				break;
			}
		}
	}

	flag = false;
	while (!flag)
	{
	printf_s("Введите свою дату рождения формата ДДММГГГГ = ");
	getline(cin, buff);
	if (buff.length() == 8)
	{
		for(char ch:buff){
			if (!isdigit(ch))
			{
				cout << "Введите корректную дату = ";
				break;
			}
		}
		int day = stoi(buff) / 1000000; 
		int month = stoi(buff) / 10000 % 100;
		int year = stoi(buff) % 10000;
		int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if ((day == 29 && month == 2 && !Findvisokosnyear(year)) || (month < 1 || month > 12) || (year < 1))
		{
			cout << "Введите корректную дату\n ";
			continue;
		}
		if (month == 2 && Findvisokosnyear(year)) {
			daysInMonth[1] = 29;
		}
		if (day < 1 || day > daysInMonth[month - 1]) break;
		else{
			Book[notescount - 1].birthdate = buff;
			flag = true;
		}
	}
	}
	printf_s("Введите свой адрес = ");
	getline(cin, Book[notescount-1].addres);
	flag = false;
	while(!flag){
		printf_s("Введите свой телефон без + = ");
		getline(cin, buff);
		flag = true;
		if (buff.length() != 12 || buff[0] !='3' && buff[1] != '7' && buff[2] != '5')
		{
			cout << "Некорректный ввод";
			flag = false;
			continue;
		}
		for (char ch:buff)
		{
			if (!isdigit(ch))
			{
				flag = false;
			}
		}
	}
	Book[notescount - 1].number = buff;
	flag = false;
	while(!flag){
		printf_s("Введите своё место работы или учёбы = ");
		getline(cin, buff);
		for (char ch:buff)
		{
			if (isdigit(ch))
			{
				flag = true;
			}
		}
		if (flag)
		{
			flag = false;
		}
		else
		{
			flag = true;
		}
	}
	printf_s("Введите свою должность = ");
	getline(cin, Book[notescount-1].placeincompany);
	printf_s("Данный контакт записан под номером %d", notescount);
	notefileout << notescount << "`" << Book[notescount - 1].fullname << "`" << Book[notescount - 1].birthdate << "`" << Book[notescount - 1].addres << "`" << Book[notescount - 1].number << "`" << Book[notescount - 1].place << "`" << Book[notescount - 1].placeincompany << '`' << endl;
	notescount++;
	autopozdr(::notescount,::notescount-2);
}
void vyvodvkonsole(int a)
{
	if (a == 0)
	{
		return ;
	}
	cout << "\n\nФИО " << Book[a - 1].fullname << endl;
	cout << "Дата рождения " << Book[a - 1].birthdate << endl;
	cout << "Адрес " << Book[a - 1].addres << endl;
	cout << "Номер " << Book[a - 1].number << endl;
	cout << "Место работы или учёбы " << Book[a - 1].place << endl;
	cout << "Должность " << Book[a - 1].placeincompany << endl;
}
void vvodvklas()
{
	string buff;
	string word = "";
	if (notefilein.peek() == EOF)
	{
		cerr << "Книга пуста" <<"\n\n\n";
		notefilein.seekg(0, ios::beg);
		return;
	}
	while (getline(notefilein, buff))
	{
		int i = 0;
			while (buff[i] != '`' && buff[i] != '\n' && buff[i] != '\0')
			{
				word += buff[i];
				i++;
			}
			notescount = stoi(word);
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].fullname = word;
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].birthdate = word;
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].addres = word;
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].number = word;
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].place = word;
			word = "";
			i++;
			while (buff[i] != '`' && buff[i] != '\n')
			{
				word += buff[i];
				i++;
			}
			Book[notescount - 1].placeincompany = word;
			word = "";
			notescount++;
	}
}
void zamena()
{
	ofstream notefileout("Note.txt");
	for (size_t i = 0; i < notescount-1; i++)
	{
		notefileout << i+1 << "`" << Book[i].fullname << "`" << Book[i].birthdate << "`" << Book[i].addres << "`" << Book[i].number << "`" << Book[i].place << "`" << Book[i].placeincompany << '`' << endl;
	}
}
void vyvodfull()
{
	for (size_t i = 0; i < notescount-1; i++)
	{
		cout << "Номер = " << i + 1 << " ФИО " << Book[i].fullname << " Дата рождения " << Book[i].birthdate << " Адрес " << Book[i].addres << " Номер " << Book[i].number << " Место работы или учёбы " << Book[i].place << " Должность " << Book[i].placeincompany << endl;
	}
}
void deleteelement(int n)
{
	string buff, word;
	printf_s("Введите желаемую операцию:\n1 - удалить ФИО \n2 - удалить Дату рождения\n3 - удалить адрес \n4 - удалить номер \n5 - удалить место занятости \n6 - удалить должность\n7 - контакт\n ");
	char m;
	cin.ignore();
	cin >> m;
	switch (m)
	{
	case '1': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n-1].fullname = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n-1].fullname = buff;
			break;
		}
		default:
			break;
		}
		break;
	}
	case '2': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n - 1].birthdate = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n - 1].birthdate = buff;
			autopozdr(notescount, notescount - 2);
			break;
		}
		}
				break;
	}
	case '3': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n - 1].addres = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n - 1].addres = buff;
			break;
		}
		}
				break;
	}
	case '4': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n - 1].number = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n - 1].number = buff;
			break;
		}
		}
				break;
	}
	case '5': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n - 1].place = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n - 1].place = buff;
			break;
		}
		}
				break;
	}
	case '6': {
		printf_s("Введите что хотите сделать:\n 1 - удалить в пустую \n 2 - удалить с заменой\n");
		cin.ignore();
		cin >> m;
		switch (m)
		{
		case '1': {
			Book[n - 1].placeincompany = "";
			break;
		}
		case '2': {
			cin.ignore();
			getline(cin, buff);
			Book[n - 1].placeincompany = buff;
			break;
		}
		}
				break;
	}
		case '7': 
		{
			if (n == 0 || notescount == 1)
			{
				return;
			}
			for (size_t i = n; i < notescount; i++)
			{
				Book[n - 1] = Book[n];
			}
			notescount--;
			break;
		}
		break;
	}
			zamena();
	}
	void poisk()
	{
		string buff;
		cout << "\nВвести нужный запрос = ";
		cin.ignore();
		getline(cin, buff);

		for (size_t i = 0; i < notescount-1; i++)
		{
			if (buff == Book[i].fullname || buff == Book[i].birthdate || buff == Book[i].addres || buff == Book[i].number || buff == Book[i].place || buff == Book[i].placeincompany)
			{
				cout << "Номер = " << i + 1 << " ФИО " << Book[i].fullname << " Дата рождения " << Book[i].birthdate << " Адрес " << Book[i].addres << " Номер " << Book[i].number << " Место работы или учёбы " << Book[i].place << " Должность " << Book[i].placeincompany << endl;
			}
			
		}
	}
int main()
{
	
	SetConsoleCP(1251);
	char swi;
	setlocale(LC_ALL, "rus");
	vvodvklas();
	autopozdr(notescount,0);
	printf_s("Введите желаемую операцию: \n 1 ввод нового контакта\n 2 вывод контакта\n 3 вывод всей книги\n 4 удаление контакта\n 5 поиск информации \n 0 выход из приложения\n ");
	scanf_s("%c", &swi);
	while(swi != '0') {
		switch (swi)
		{
		case '1': {
			cin.ignore();
			vvodsklavy();
			break;
		}
		case '2': {
			printf_s("Введите желаемый номер контакта = ");
			int a;
			cin >> a;
			vyvodvkonsole(a);
			break;
		}
		case '3': {
			vyvodfull();
				break;
		}
		case '4': {
			printf_s("Введите номер контакта = ");
			int n;
			cin >> n;
			deleteelement(n);
			break;
		}
		case '5':{
			poisk();
			break;
		}
		case '0':
			return 0;
		default:
			cin.ignore();
			break;
		}
		printf_s("Введите желаемую операцию: \n 1 ввод нового контакта\n 2 вывод контакта\n 3 вывод всей книги\n 4 удаление контакта\n 5 поиск информации\n 0 выход из приложения\n ");
		cin >> swi;
	}
}