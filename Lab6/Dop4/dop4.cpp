#include<iostream>
#include <string>
int main()
{
	int k;
	std::cin >> k;
	long long int b;
	std::string a{ '1' };
	for (int i{ 1 };i < k;i++)
	{
		b = pow(2, i);
		a = a + std::to_string(b);
	}
	std::cout << a << std::endl;
	std::cout << a[k-1];
	return 0;
}