#include<iostream>
using namespace std;
int main()
{
	int n;
	int left = 0;
	cin >> n;
	int right = n - 1;
	float* x = new float[n];
	for (int i = 0; i < n; i++)
	{
		cin >> *(x + i);
	}
	while (left < right)
	{
		while (*(x+left) > 0 && left<right)
		{
			left++;
		}
		while (*(x + right) < 0 && left < right)
		{
			right--;
		}
		if (left < right)
		{
			swap(*(x + left), *(x + right));
		}

	}
	for (int i = 0; i < n; i++)
	{
		cout << * (x + i) << " ";
	}
	delete[] x;
	return 0;

}