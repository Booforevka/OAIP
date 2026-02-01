#include<iostream>
#include<fstream>
#include<string>
#include<Windows.h>
using namespace std;
int main()
{
	SetConsoleCP(1251);
	setlocale(LC_ALL,"rus");
	string buff;
	ifstream fin("File1.txt");
	ofstream fout("File2.txt");
	int counts = 0;
	while (getline(fin,buff))
	{

		int count = 0;
		bool flag = false;
		for (char ch : buff)
		{
			if ((ch>=65 && ch<=122) || (ch >= 192-256 && ch <= 255-256 ))
			{
				if (!flag)
				{
					count++;
					flag = true;
				}
			}
			else
			{
				flag = false;
			}
		}
		if (count == 1)
		{
			for (char ch:buff)
			{
				if (ch!=' ')
				{
					counts++;
				}
			}
			fout << buff << endl;  
		}
	}
	fout << "Кол-во символов " << counts;
	fin.close();
	fout.close();
	return 0;
}