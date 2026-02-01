#include<iostream>
#include<string>
#include<Windows.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int m, count, k{ 0 };
	string N;
	cin >> N;
	cin >> m;
	count = size(N);
	int* array1 = new int[count];
	for (int i = 0; i < count-1; i++)
	{
		if (int(N[i]-'0') % m == 0)
		{
			*(array1 + k) = int(N[i] - '0');
			k++;
		}
	}
	for (int i = 0; i < k; i++)
	{
		cout << *(array1 + i) << " ";
	}
}