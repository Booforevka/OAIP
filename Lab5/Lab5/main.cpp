#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "russian");
	double a, b, c,d,x1,x2;
	cout << "Введите три значения" << endl;
	cin >> a >> b >> c;
	d = pow(b, 2) - 4 * c * a;
	if(d >= 0)
	{
		x1 = ((-b - sqrt(d)) / (2 * a));
		x2 = ((-b + sqrt(d)) / (2 * a));
		cout << x1 << endl << x2;
	}
	else
	{
		cout << "Нет корней";
	}
}