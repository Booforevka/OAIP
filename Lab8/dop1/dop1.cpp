#include <iostream>
using namespace std;
int main()
{
	int k = 0;
	int n,a;
	cin >> n;
	for (int i{ 1 };i <= n;i++)
	{
		cin >> a;
		if (i % 2 == 0)
		{
			k += a;
		}
	}
	cout << k;
}