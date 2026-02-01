#include<iostream>
#include<cmath>
#include<stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	float a, b, e{ 0.0001 }, x{ 0 };
	printf("Введите a и b \n");
	scanf_s("%f %f", &a, &b);
	while (abs(a - b) > 2 * e)
	{
		x = (a + b) / 2;
		if ((sin(x)+2+x) * (sin(a) + 2 + a) <= 0)
		{
			b = x;
		}
		else
		{
			a = x;
		}
	}
	printf("Корень уравнения e^x+x-4 равен %f", x);
	return 0;
}