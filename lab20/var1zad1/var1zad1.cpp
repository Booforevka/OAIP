#include<iostream>
#include<fstream>
#include<string>
#include<Windows.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	SetConsoleCP(1251);
	string buff;
	int countA = 0;
	int countB = 0;
	int i = 0;
	ifstream fin("File1.txt");
	ofstream fout("File2.txt");
	while (getline(fin, buff))
	{
		countA += sizeof(buff);
		if (++i % 2 == 0)
		{
			fout << buff << endl;
			countB += sizeof(buff);
		}
	}
	printf_s("Размер первого файла = %d", countA);
	printf_s("Размер Второго файла = %d", countB);
	return 0;
}