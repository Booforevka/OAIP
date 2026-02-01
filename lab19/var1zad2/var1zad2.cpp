#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;
	int chisla[50], n{ 0 };
	if (fopen_s(&File1, "fileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "fileB.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	int num;
	int k;
	cin >> k;
	while (fscanf_s(File1, "%d", &num) != EOF)
	{
		if (num % k == 0)
		{
			fprintf_s(File2, "%d ", num);
		}
	}
	fclose(File1);
	fclose(File2);
	return 0;
}