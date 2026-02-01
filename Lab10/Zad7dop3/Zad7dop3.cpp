#include <iostream>
using namespace std;
int main()
{
	int maxcount{0}, count{0}, array1[100], n;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Введите элемент " << i + 1 << " = ";
		cin >> array1[i];
	}
	for (int i = 1; i <= n; i++)
	{
		if (array1[i-1] == array1[i])
		{
			count += 1;
			if (maxcount < count)
			{
				maxcount = count;
			}
		}
		else
		{
			count = 0;
		}
	}
	cout << maxcount;
	return 0;
}