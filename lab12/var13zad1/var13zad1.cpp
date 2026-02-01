#include<iostream>
#include<algorithm>
using namespace std;
int main()
{
	int n, count{ 0 };
	cin >> n;
	int* X = new int[n];
	for (int i = 0; i < n; i++)
	{
		cin >> *(X + i);
	}	
	sort(X, (X + n));
	for (int i = 0; i < n; i++)
	{
		if (*(X+i)!=*(X+i+1)){
			count++;
		}
	}
	cout << count;
	return 0;
}