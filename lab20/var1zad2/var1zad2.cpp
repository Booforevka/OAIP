#include<iostream>
#include<fstream>
#include<string>
using namespace std;
string buff;
ofstream fout("FileA.txt");
ifstream fin("FileA.txt");
void vvod(string buff)
{
	getline(fin, buff);
}
void vyvod(string buff)
{
	fout << buff << endl;
}
int main()
{
	setlocale(LC_ALL, "rus");
	getline(cin, buff);
	vyvod(buff);
	vvod(buff);
	string chislo = "";
	for (char ch:buff)
	{
		if (isdigit(ch))
		{
			chislo += ch;
		}
		if (ch == ' ' && chislo != "")
		{
			char* cptr = &chislo[0];
			if (int i = atoi(cptr) % 2 != 0 )
			{
				cout << chislo << " ";
			}
			chislo = "";
		}
	}
}
