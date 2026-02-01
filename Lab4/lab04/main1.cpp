#include <stdio.h>
#include <conio.h>
#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL,"Russian");
	int a;
	char b;
	cout << "Введите размер = ";
	cin >> a;
	cout << "Введите Символ = ";
	cin >> b;
	for (int c{ 1 };c <= a;c++ )
	{
		for (int i{ 1 };i <= a;i++ )
		{
			printf(" %c ",b);
		}
		printf("%s \n \b","");
	}
	return 0;
}