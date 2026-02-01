#include<stdio.h>
#include <iostream>
using namespace std;
int main()
{
	float a{-1.4}, m{16}, w, r, j[3]{0.5,9.1,5};
	for (int i = 0; i<=2 ; i++)
	{
		w = tan(a / 3) + exp(a / m);
		r = 0.9 * sqrt(w + j[i]) + abs(pow(a, 2) - 1);
		printf("%f %f %f \n",w, r, j[i]);
	}
}