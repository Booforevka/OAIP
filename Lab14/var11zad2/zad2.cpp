#include<iostream>
#include<time.h>
using namespace std;
int main()
{
		int A[4][4];
		int srednee{ 0 }, sum{ 0 };
		srand(time(0));
		for (int p = 0; p < 4; p++)
		{
			for (int i = 0; i < 4; i++)
			{
				*(*(A + p) + i) = rand() % 20 + 1;;
			}
		}
		
		for (int i = 0; i < 4; i++)
		{
			*(*(A+i)) *= -1;
			sum += *(*(A + i));
		}
		for (int i = 0; i < 4; i++)
		{
			for (int p = 0; p < 4; p++)
			{
				cout << A[i][p] << " ";
			}
			cout << endl;
		}
		srednee = sum / 4;
		cout << srednee << endl;
		for (int p = 0; p < 4; p++)
		{
			for (int i = 0; i < 4; i++)
			{
				cout << (*(*(A + p) + i)) - srednee << " ";
			}
			cout << endl;
		}
		return 0;
	}