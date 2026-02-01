#include<iostream>
#include<fstream>
#include<string>
#include<Windows.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	SetConsoleCP(1251);
	string buff,word;
	int i = 0;
	int count = 0;
	int lcount = 0;
	ofstream fout("File2.txt");
	getline(cin, buff);
	while(buff[i] !='\0')
	{
		for (int n = 0;n < 50;i++, n++,count++) {
			if (buff[i] != ' ' && buff[i] != '\0')
			{
				word += buff[i];
				continue;
			}
			else
			{
				if (buff[i] != '\0' && buff[i] == ' ')
				{
					i++;
				}
			}
			break;
		}
		for (size_t i = 0; i < count; i++)
		{
			if (word[i] == 'õ' || word[i] == 'Õ')
			{
				fout << word << " ";break;
			}
		}
		count = 0;
		word = "";
	}

}
