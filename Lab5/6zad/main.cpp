#include <iostream>
#include <stdio.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "russian");
	int a;
	cout << "Хочешь поехать куда-то?(1- да, 2- нет) = ";
	cin >> a;
	switch (a)
	{
	case 1: {
		puts("1- К бабушке, 2- В город, 3 - На природу");
			cin >> a;
			switch (a)
			{
			case 1:  puts("Неплохая идея");break;
			case 2: puts("Надо будет придумать куда сходить");break;
			case 3: puts("Пошли собираться тогда");break;
			default:puts("Введите от одного до трёх");
			}break;

	}
	case 2:puts("Можем и дома посидеть :)");break;
	default:puts("ДВА ВАРИАНТА ОТВЕТА ТОЛЬКО");
		break;
	}
}