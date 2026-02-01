#include<stdio.h>
#include <iostream>
using namespace std;
int main()
{
	double  m{ 16 }, w, r, j{ 0 };
	double a[3]{ 0.2,-4,0.6 };
	int i;
	do
	{
		i = 0;
		j = j + 0.1;
		for (;i < 3;i++) 
		{
			w = tan(a[i] / 3) + exp(a[i] / m);
			r = 0.9 * sqrt(w + j) + abs(pow(a[i], 2) - 1);
			printf("%f %f %f \n", w, r, j);
		}
	} while (j <0.4);
}