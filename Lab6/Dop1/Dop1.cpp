#include<iostream>
using namespace std;
int main()
{
	int i{ 0 };
	float p, q;
	cin >> p >> q;
	while (p < q)
	{
		i = i + 1;
		p = p + p * 0.03;
	}
	cout << i;
}