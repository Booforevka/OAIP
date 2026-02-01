#include <iostream>
#include<vector>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int k{ 0 };
	int n;
	cout << "Введите размер последовательности = ";
	cin >> n;
	vector<int> posl(n);
	for (int i{ 0 };i < n;i++)
	{
		cout << i+1 <<"- Элемент последовательности = ";
		cin >> posl[i];
	}
	for (int i{ 0 };i < n;i++)
	{
		if (posl[i] < 0)
		{
			k = i+1;
		}
	}
	cout << "Порядковый номер последнего отрицательного числа = " << k;
}