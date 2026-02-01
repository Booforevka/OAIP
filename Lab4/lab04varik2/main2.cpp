#include <iostream>
using namespace std;
int main()
{
	int a, b, area,perimetr;
	a = 1;
	b = 2;
	area = a * b;
	perimetr = 2 * a + 2 * b;
	while (area!=perimetr)
	{
		a = a + 1;
		b = a * 2;
		area = a * b;
		perimetr = 2 * a + 2 * b;
	}
	cout << a<< endl << b;
	return 0;
}