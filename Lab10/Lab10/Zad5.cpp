#include <iostream>
#include <stdio.h>
#include <cstdlib>
#include<time.h>
using namespace std;
void random(int n, int array1[])
{
	srand(time(NULL));
	for (int i = 0; i < n; i++)
	{
		array1[i] = 1 + rand() % 100;
	}
}
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	int array1[1000];
	int array2[1000];
	cout << "¬ведите размер массива = " << endl;
	cin >> n;
	random(n, array1);
	for (int i = 0; i < n; i++)
	{
		cout << array1[i] << endl;
	}
	cout << "2 массив" << endl;
	int p = 0;
	int i = 0;
	while (p < 5 and i < n)
	{
		if (array1[i] % 2 != 0)
		{
			array1[i] = -1;
			p += 1;
		}
		i += 1;
	}
	for (int i = 0; i < n; i++)
	{
		cout << array1[i] << endl;
	}
	cout << "3 массив " << endl;
	int n2{ 0 };
	for (int i{0};i<n;i++)
	{
		if (array1[i] != -1)
		{
			array2[n2] = array1[i];
			n2 += 1;
		}
	}
	for (int i = n2; i <=(n+3); i++)
	{
		array2[i] = 0;
	}
	for (int i = 0; i < n2+3; i++)
	{
		cout << array2[i] << endl;
	}
	return 0;
}