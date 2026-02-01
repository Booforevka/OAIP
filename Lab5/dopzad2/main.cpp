#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "russian");
	int a, b, c, r, s, t;
	cout << "Введите размеры коробки";
	cin >> a >> b >> c;
	cout << "Введите размеры упаковки";
	cin >> r >> s >> t;
	if (a<r && b<s && c<t)
	{ 
		cout << "Возможно упаковать";
	}
	else
	{
		cout << "Невозможно упаковать";
	}
	return 0;
}