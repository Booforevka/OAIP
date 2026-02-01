#include<iostream>
#include<time.h>
using namespace std;
void random(int* X, int* Y)
{
	srand(time(NULL));
	for (int i = 0; i < 10; i++)
	{
		*(X + i) = (1 + rand()) % 100;
		*(Y + i) = (1 + rand()) % 100;
	}
}
int main()
{
	int max{ 0 }, count{ 0 };
	int* X = new int[10];
	int* Y = new int[10];
	random(X, Y);
	for (int i = 0; i < 10; i++)
	{
		if (*(X+i) > max )
		{
			max = *(X + i);
		}
	}
	for (int i = 0; i < 10; i++)
	{
		cout << *(X + i) << " ";
	} cout << endl;
	for (int i = 0; i < 10; i++)
	{
		cout << *(Y + i) << " ";
	}cout << endl;
	int i{ 0 };
	do {
		while (max != *(Y + i) && i != 10)
		{
			count++;
			i++;
		}
		if (count == 10)
		{
			cout << max;
		}
		i = 0;
	} while (count != 10);
}