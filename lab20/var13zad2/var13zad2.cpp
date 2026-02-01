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
	int krugotkr{0}, krugzakr{ 0 }, kvadrotkr{ 0 }, kvadrzakr{ 0 }, figotkr{ 0 }, figzakr{ 0 }, uglotkr{ 0 }, uglzakr{ 0 };
	getline(cin, buff);
	vyvod(buff);
	vvod(buff);
	for (char ch: buff)
	{
		switch (ch)
		{
		case'(':krugotkr++;break;
		case')':krugzakr++;break;
		case'[':kvadrotkr++;break;
		case']':kvadrzakr++;break;
		case'{':figotkr++;break;
		case'}':figzakr++;break;
		case'<':uglotkr++;break;
		case'>':uglzakr++;break;
		default:
			break;
		}
	}
	cout << " Кол-во скобок разного вида : \n" << "Круглые открытых и закрытых = " << krugotkr << " " << krugzakr << endl << "Квадратные =  " << kvadrotkr << " " << kvadrzakr << endl << "Фигурные =  "<< figotkr << " " << figzakr << endl << "Угловые =  " << uglotkr<< " " << uglzakr << endl;
	fin.close();
	fout.close();
	return 0;
}