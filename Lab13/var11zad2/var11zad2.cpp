#include<iostream>
#include<cstring>
#include<stdio.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "RU");
	char *stroka1 = new char[1000];
	cin.getline(stroka1, 1000);
	int n = strlen(stroka1);
	int worldindex{ 1 }, stroka1index{ 0 }, maxletter{ 0 }, maxworldletter{ 0 }, position{ 0 };
	for (int i = 0; i < n; i++)
	{
		
		if (*(stroka1+i) != ' ' && *(stroka1 + i )!= '\0')
		{
			maxletter++;
		}
		else
		{
			maxletter = 0;
			worldindex++;
		}
		if (maxworldletter<maxletter)
		{
			maxworldletter = maxletter;
			stroka1index=i-maxletter+1;
			position = worldindex;
		}
	}
	delete[] stroka1;
	printf_s("Максимальное слово состоит из %d букв \nПервая буква имеет индекс = %d\nи по счёту = %d ", maxworldletter, stroka1index, position);
	return 0;
}