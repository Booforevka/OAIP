#include <iostream>
using namespace std;
float min_d(float y[],int n, float d)
{
	for (int i{ 0 };i < n;i++)
	{
		if (d > y[i])
		{
			d = y[i];
		}
	}
	return d;
}
float proizvedenie1(float y[], float d)
{
	float q{ 1 };
	for (int i{ 0 };i < 4;i++)
	{
		q *= 4*y[i] + d;
	}
	return q;
}
void proizvedenie2(float x[])
{
	float t{ 0.5 };
	float y2;
	while (t <= 3)
	{
		y2 = 1;
		if (t <= 2)
		{
			y2 = cos(t * t);
		}
		if (t>2)
		{
			for (int i{ 0 };i < 5;i++)
			{
				y2 *= x[i] + t;
			}
		}
		cout << "y = " << y2 << " t = " << t << endl;
		t += 0.5;
	}
}
int main()
{
	setlocale(LC_ALL, "rus");
	cout << "¬ведите n = ";
	float y[100];
	float x[100];
	float d, n;
	cin >> n;
	for (int i{ 0 };i < n;i++)
	{
		cout << i + 1 << "-ый Ёлемент массива y= ";
		cin >> y[i];
	}
	d = y[0];
	double q = proizvedenie1(y,d);
	double mind = min_d(y,n,d);
	cout << "q = " << q <<endl << "d =" << mind << endl;
	for (int i{ 0 };i < n;i++)
	{
		cout << i + 1 << "-ый Ёлемент массива x= ";
		cin >> x[i];
	}
	proizvedenie2(x);
	return 0;
}