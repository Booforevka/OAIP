
#include<iostream>
#include <cstring>
using namespace std;
int main()
{
	setlocale(LC_ALL, "ru");
	char stroka[1000];
	char konec[10];
	char word[100];
	size_t lettercount{ 0 };
	cin.getline(stroka, 1000);
	cin.getline(konec, 10);
	size_t dlinakonca = strlen(konec);
	size_t len = strlen(stroka);
	for (int i = 0; i < len;)
	{
		while (stroka[i + lettercount] != ' ' && stroka[i + lettercount] != '\0')
		{
			lettercount++;
		}
		strncpy_s(word, stroka + i, lettercount);
		if (strcmp(word + lettercount - dlinakonca,konec) == 0)
		{
			cout << word << ' ';
		}
		i += lettercount + 1;
		lettercount = 0;
		for (size_t k = 0; k < strlen(word); k++)
		{
			word[k] = ' ';
		}
	}
}
