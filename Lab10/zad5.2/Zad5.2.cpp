#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int n{ 0 };
	int array1[100];
	int array2[100];
	cout << "Введите кол-во элементов массива = ";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Введите " << i+1 << " элемент массива = ";
		cin >> array1[i];
	}
	for (int i = 0; i < n; i++)
	{
		for (int j = i+1; j < n; j++)
		{
			if (array1[i] == array1[j] and array1[i] != -1) {
				array1[j] = -1;
			}
		}
	}
	int j{ 0 };
	for (int i = 0; i < n; i++)
	{
		if (array1[i]!= -1)
		{
			array2[j] = array1[i];
			j += 1;
		}
	}
	cout << "Получаемый массив" << endl;
	for (int i{ 0 };i < j;i++)
	{
		cout << array2[i] << " ";
	}
	return 0;
}