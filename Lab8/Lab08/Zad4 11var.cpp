#include <iostream>
#include<algorithm>
using namespace std;
float sinus(float a, float q)
{
	return 2 * a + q * sin(a);
}
float proizvedenie1(float y[], int n)
{
	float q{ 4 };
	for (int i{ 1 };i <= n;i++)
	{
		q *= (y[i-1] / i * i + 1);
	}
	return q;
}
float proizvedenie2(float y[],int n)
{
	float k{ 1 };
	float min_y = y[1];
	for (int i = 0; i < n; i++)
	{
		if (min_y > y[i]) {
			min_y = y[i];
		}
	}
	for (int i{ 0 };i < n;i++)
	{
		k *= y[i] + min_y;
	}
	cout << "miny = " << min_y << endl;
	return k;
}
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	float a;
	float y[100];
	cout << "¬ведите а и n = ";
	cin >> a >> n;
	for (int i{ 0 };i < n;i++)
	{
		cout << i+1 << "-ый Ёлемент массива= ";
		cin >> y[i];
	}
	float q = proizvedenie1(y, n);
	float s = sinus(a, q);
	for (int i{ 0 };i < n;i++)
	{
		cout << i+1 << "-ый Ёлемент массива= ";
		cin >> y[i];
	}
	float k = proizvedenie2(y, n);
	cout << "q = " << q << endl<< "k = " << k << endl << "s = " << s;
	return 0;
}