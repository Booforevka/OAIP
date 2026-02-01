#include<stdio.h>
#include <iostream>
using namespace std;
int main()
{
	double a{ -1.4 }, m{ 16 }, w, r;
	double j{ 1.8 };
	while (j <= 3.2)
	{
		w = tan(a / 3) + exp(a / m);
		r = 0.9 * sqrt(w + j) + abs(pow(a, 2) - 1);
		printf("%f %f %f \n", w, r, j);
		j = j + 0.2;
	}
}