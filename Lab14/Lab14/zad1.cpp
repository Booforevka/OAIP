#include <iostream>
#include<time.h>
using namespace std;
int main()
{ 
	int r{ 0 };	
	int A[4][4];
		srand(time(0));
	for (int p = 0; p < 4; p++)
	{
		for (int i = 0; i < 4; i++)
		{
			A[p][i] = rand() % 20 + 1;
		}
	}
	int max = A[0][0];
	for (int i = 0; i < 4; i++)
	{
		if (A[i][i] > max)
		{
			max = A[i][i];
			r = i;

		}
	}
	for (int i = 0; i < 4; i++)
	{
		for (int p = 0; p < 4; p++)
		{
			cout << A[i][p] << " ";
		}
		cout << endl;
	}
	for (int i = 0; i < 4; i++)
	{
		cout << A[r][i]<< " ";
	}
	cout <<endl <<max << " ";
	return 0;
}