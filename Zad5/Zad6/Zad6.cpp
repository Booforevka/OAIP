#include<iostream>
#include<cmath>
#include<stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	float a, b, e{ 0.0001 }, x{ 0 };
	printf("¬ведите a и b \n");
	scanf_s("%f %f",&a,&b);
	while (abs(a - b) > 2 * e)
	{
		x = (a + b) / 2;
		if ((2*x + pow(x,3) - 7) * (2 * a + pow(a, 3) - 7) <= 0)
		{
			b = x;
		}
		else
		{
			a = x;
		}
	}
	printf(" орень уравнени€ 2x + x^3 Ц 7 равен %f", x);
	return 0;
}