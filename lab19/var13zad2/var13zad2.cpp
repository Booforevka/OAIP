#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;char stroka[1000];
	if (fopen_s(&File1, "F1.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "F2.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	int num;
	int i{ 0 };
	while(fgets(stroka,sizeof(stroka),File1))
	{
		if (isdigit(stroka[0]))
		{
			fputs(stroka, File2);

		}
	}
	fclose(File1);
	fclose(File2);
	return 0;
}