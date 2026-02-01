#include<iostream>
#include<fstream>
#include<string>
using namespace std;
int main()
{
	string buff;
	ifstream fin("File1.txt");
	ofstream fout("File2.txt");
	int count = 0;

	while(getline(fin, buff))
	{
		for (char ch : buff)
		{
			if (ch == ' ')
			{
				count++;
			}
		}
		if (count > 2)
		{
			fout << buff << endl;
		}
		count = 0;
	}
	fin.close();
	fout.close();
	return 0;
}