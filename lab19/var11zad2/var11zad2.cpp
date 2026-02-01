#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;
	FILE* File3 = nullptr;
	FILE* File4 = nullptr;
	int num1,num2,num3;
	int chisla[50], n{ 0 };
	if (fopen_s(&File1, "fileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "fileB.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File3, "fileC.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File4, "fileD.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	while (fscanf_s(File1, "%d ", &num1) != EOF)
	{
		fscanf_s(File2, "%d ", &num2);
		fscanf_s(File3, "%d ", &num3);
		fprintf_s(File4, "%d %d %d ", num1, num2, num3);
	}
	fclose(File1);
	fclose(File2);
	fclose(File3);
	return 0;
}