#include<iostream>
#include<vector>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	int c{ 0 };
	int n;
	cout << "¬ведите размер последовательности = ";
	cin >> n;
	vector<int> posl(n);
	for (int i{ 0 };i < n;i++)
	{
		cout << i + 1 << "- Ёлемент последовательности = ";
		cin >> posl[i];
	}
	for (int i{ 1 };i < n-1;++i)
	{
		if ((posl[i - 1] < posl[i] && posl[i] > posl[i+1]) || (posl[i-1]>posl[i] && posl[i]<posl[i+1]))
		{
			c += 1;
		}
	}
	if (n == 1)
	{
		cout << "ѕоследовательность пилообразна€";
	}
	if (c == n-2)
	{
		cout << "ѕоследовательность пилообразна€";
	}
}