#include <iostream>
#include <stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "russian");
	int k;
	printf("Сколько вам лет = ");
	scanf_s("%d",&k);
	if (k > 4)
	{
		printf("Вам %d лет", k);
	}
	else if (k<=4 and k>=2 )
	{
		printf("Вам %d года", k);
	}
	else if (k == 1)
	{
		printf("Вам %d год", k);
	}
	return 0;
}