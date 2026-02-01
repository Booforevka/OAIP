#include<iostream>
#include<stdio.h>
using namespace std;
int main() 
{
	setlocale(LC_ALL, "rus");
	int osadki[100];
	int n;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Введите элемент " << i + 1 << "дня = ";
		cin >> osadki[i];
	}
	int sum1{ 0 }, summax{ 0 }, k{ 0 };
	for (int i = 0; i < (n-6); i++)
	{
		sum1 = 0;
		int m = i;
		for (int j{ 0 }; j < 7; j++)
		{
			sum1 += osadki[m];
			m += 1;
		}
		if (sum1 > summax)
		{
			summax = sum1;k = i+1;
		}
	}
	printf_s("Сумма осадков за 7 дней начиная с дня %d до %d включительно = %d \n", k,k+6 ,summax);
	return 0;
}