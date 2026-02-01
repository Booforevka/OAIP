#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int array1[100],n;
	int count{ 0 };
	cin >> n;
	for ( int i = 0; i < n; i++)
	{
		cout << "Введите элемент " << i+1 << " = ";
		cin >> array1[i];
	}
	for (int i = 0; i < n-1; i++)
	{
		if (array1[i] == array1[i + 1])
			count += 1;
	}
	cout << count;
	return 0;
} 