#include<iostream>
#include<fstream>
#include<string>
using namespace std;
int main()
{
	string buff;
	ifstream fin("File1.txt");
	ofstream fout("File2.txt");
	while (getline(fin, buff))
	{
		string word,secondword;
		int i = 0;
		int count = 0;
		int k = 0;
		bool flag = false;
		while (buff[i] != '\0' && !(flag))
		{
			i = k;
			for (int n = 0;n < 50;i++, k++, n++) {
				if (buff[i] != ' ' && buff[i] != '\0')
				{
					word += buff[i];
					continue;
				}
				break;
			}
			while (buff[i] != '\0') {
				if (buff[i] != ' ') {
					secondword += buff[i];
				}
				else {
					if (secondword == word) {
						count++;
					}
					secondword = ""; // Reset for next word
				}
				i++;
			}
			if (word == secondword)
			{
				count++;
			}
			if (count >= 2)
			{
				fout << buff << endl;
				flag = true;
			}
		}
		flag = 0;
		word = "";
		secondword = "";
	}
}
