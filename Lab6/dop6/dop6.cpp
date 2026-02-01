#include<iostream>
using namespace std;
int main() {
	string a;
	cin >> a;
	string b;
	for (char char1:a)
	{
		if (char1 != '3' && char1 !='6')
		{
			b = b + char1;
		}
	}
	cout << b;
	return 0;
}