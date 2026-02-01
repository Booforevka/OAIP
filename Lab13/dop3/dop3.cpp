#include<iostream>
#include <cstring>
using namespace std;
int main()
{
	setlocale(LC_ALL, "ru");
	char stroka[1000];
	char stroka2[1000];
	char word[100];
	char word2[100];
	size_t lettercount{ 0 };
	cin.getline(stroka, 1000);
	cin.getline(stroka2, 1000);
	size_t len = strlen(stroka);
	for (int i = 0; i < len;)
	{
		while (stroka[i + lettercount] != ' ' && stroka[i + lettercount] != '\0')
		{
			lettercount++;
		}

		strncpy_s(word, stroka + i, lettercount);
		while(strcmp(word, stroka2)<0)
}