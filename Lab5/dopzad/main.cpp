#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "russian");
	float r1, r,p,q,s,a;
	cout << "Введите радиус и размер диагоналей = ";
	cin >> r >> p >> q;
	s= (p * q) / 2;
	a = sqrt((p/2 * p/2) + (q/2 * q/2));
	r1 = (s*2/4)/a ;
	if (r<=r1)
	{
		cout << "Пройдёт";
	}
	else
	{
		cout << "Не пройдёт";
	}
	return 0;
}