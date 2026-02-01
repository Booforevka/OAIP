#include<iostream>
#include<cmath>
#include<stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	double n, a, b, y1, y2, s{ 0 }, s4{ 0 }, s1{ 0 }, s2{ 0 }, s3{ 0 }, h1, h2;
	n = 200;
	a = 2;
	b = 7;
	h1 = (b - a) / n;
	float x = a;
	printf("Функция (sinx)^2 + 1 ");
	while (x < b)//методом трапеции
	{
		y1 = pow(sin(x),2)+1;
		x += h1;
		y2 = pow(sin(x), 2) + 1;
		s = h1 * ((y1 + y2) / 2);
		s4 += s;

	}
	printf(" По методу трапеции с ходом h1 = %f, s = %f \n", h1, s4);
	h2 = ((b - a) / (2 * n));//методом Параболлы
	n = 200;
	a = 2;
	b = 7;
	x = a + 2 * h2;
	for (int i{ 1 };i < n;i++)
	{
		s2 += (pow(sin(x), 2) + 1);
		x += h2;
		s1 += (pow(sin(x), 2) + 1);
		x += h2;
	}
	s3 = (h2 / 3) * ((pow(sin(a), 2) + 1) + 4 * (pow(sin(a+h2), 2) + 1) + 4 * s1 + 2 * s2 + (pow(sin(b), 2) + 1));
	printf(" По методу параболлы с ходом h2 = %f, s = %f \n", h2, s3);
	return 0;
}