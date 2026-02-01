#include<iostream>
#include<stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int n, m{ 0 };
	cin >> n;
	float sum{ 0 };
	float* x = new float[n];
	float* y = new float[n];
	for (int i = 0; i < n; i++)
	{
		cin >> *(x + i);
	}
	for ( int i = 0;  i < n;  i++)
	{
		sum += *(x + i);
	}
	sum = sum / n;
	printf_s("Среднее арифмитическое = % .0f ", sum);
	for (int i = 0; i < n; i++)
	{
		if (*(x + i) <  sum)
		{
			*(y + m) = *(x + i);
			m++;
		}
	}
	for (int i = 0; i < n; i++)
	{
		if (*(x + i) >= sum)
		{
			*(y + m) = *(x + i);
			m++;
		}
	}cout << endl;
	for (int i = 0; i < n; i++)
	{
		cout << *(y + i) << " ";
	}
	delete[] x, y;
	return 0;
}