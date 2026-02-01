#include<iostream>
#include<time.h>
#include<stdio.h>
using namespace std;
void random(int *x,int *y,int n)
{
	srand(time(NULL));
	for (int i = 0; i < n; i++)
	{
		*(x + i) = (1+rand()) % 100;
		*(y + i) = (1 + rand()) % 100;
	}
}
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	cin >> n;
	int max{ 0 };
	bool otvet=false;
	int* x = new int[n];
	int* y = new int[n];
	random(x, y,n);
	for (int i = 0; i < n; i++)
	{
		cout << *(x + i) << " ";
	}
	cout << endl;
	for (int i = 0; i < n; i++)
	{
		cout << *(y + i) << " ";
	}
	for (int i = 0; i < n; i++)
	{
		if (max < *(x+i))
		{
			max = *(x + i);
		}
	}
	for (int i = 0; i < n; i++)
	{
		if (max == *(y + i))
		{
			otvet = 1;
		}
	}
	if (otvet)
	{
		printf_s("Ёлемент %d есть в массиве Y \n",max);
	}
	else
	{
		printf_s("Ёлемента %d нет в массиве Y \n", max);
	}
}