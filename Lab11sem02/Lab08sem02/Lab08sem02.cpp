#include<iostream>
using namespace std;
double primer(int n, double x)
{
	if (n == 0)
		return 0;
	if (n == 1)
		return 2 * x;
	if (n > 1)
		return ((2.0 * n) / (n - 1)) * primer(n - 1, x) + ((n - 1.0) / (2.0 * n)) * primer(n - 2, x);
}
int primer2(int n, int x)
{
	if (x == 1)
		return 1;
	if ((n % x) == 0 && x > 1)
		return primer2(n, x - 1) + 1;
	if ((n % x) != 0 && x > 1)
		return primer2(n, x - 1);
}
int dn(int n)
{
	return primer2(n, n);
}
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	double x;
	while (true)
	{
		cout << "Введите n = ";
		cin >> n;

		if (cin.fail()) {
			cout << "Ошибка: введите целое число\n";
			cin.clear(); 
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера ввода
			continue;
		}

		if (n >= 0)
			break;
		else
			cout << "Ошибка: n должно быть неотрицательным\n";
	}
	while (true)
	{
		cout << "Введите x = ";
		cin >> x;

		if (cin.fail()) {
			cout << "Ошибка: введите число с точкой \n";
			cin.clear(); 
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера ввода
			continue;
		}
		break;
	}
	//cout << "Получаемый ответ в первой задаче = " << primer(n, x) << " при x = " << x << " и n = " << n << endl;
	while (true)
	{
		cout << "Введите n = ";
		cin >> n;

		if (cin.fail()) {
			cout << "Ошибка: введите целое число\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера ввода
			continue;
		}

		if (n > 0)
			break;
		else
			cout << "Ошибка: n должно быть больше нуля\n";
	}
	cout << "Получаемый ответ во второй задаче = " << dn(n) << " при n = " << n << endl;
	return 0;
}
