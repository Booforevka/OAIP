#include <iostream>
#include<time.h>
#include<stdio.h>
int random(int n, int *array1, int *array2) {
	srand(time(NULL));
	for (int i = 0; i < n; i++)
	{
		*(array1 + i)=  1 + rand() % 100;
		*(array2 + i) = 1 + rand() % 100;
	}
	return 0;
}
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int n, z, count1{ 0 }, count2{ 0 };
	cin >> n;
	cin >> z;
	int *array1 = new int[n];
	int *array2 = new int[n];
	random(n, array1, array2);
	for (int i = 0; i < n; i++)
	{
		if (*(array1+i) < z)
		{
			count1++;
		}
		if (*(array2+i) < z)
		{
			count2++;
		}
	}
	if (count1 > count2)
	{
		count1 += count2;
		printf_s("Кол-во чисел меньших %d = %d \nМассив с меньшим кол-вом чисел меньше %d: \n", z, count1, z);
		for (int i = 0; i < n; i++)
		{
			cout << *(array2 + i) << " ";
		}
		printf_s("\nМассив с большим кол-вом чисел меньше %d:\n", z);
		for (int i = 0; i < n; i++)
		{
			cout << *(array1 + i) << " ";
		}
		cout << endl;
	}
	else
	{
		count1 += count2;
		printf_s("Кол-во чисел меньших %d = %d \nМассив с меньшим кол-вом чисел меньше %d: \n", z, count1,z);
		for (int i = 0; i < n; i++)
		{
			cout << *(array1 + i) << " ";
		}
		printf_s("\nМассив с большим кол-вом чисел меньше %d:\n", z);
		for (int i = 0; i < n; i++)
		{
			cout << *(array2 + i) << " ";
		}
	}
	delete[] array1, array2;
	return 0;
}