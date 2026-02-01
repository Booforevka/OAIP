#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	cin >> n;
	int *array1 = new int[n];
	for ( int i = 0; i < n; i++)
	{
		cin >> *(array1 + i);
	}
	int min = 1;
	for (int i = 0; i <n; i++)
	{
		if (*(array1+i) == i+1)
		{
			min++;
		}
	}
	cout << " Минимальное число = " << min;
	delete[] array1;
	return 0;
}