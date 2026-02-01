#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;
	int chisla[50]{0}, n{0};
	bool flag;
	if (fopen_s(&File1, "fileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "fileB.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	int num;
	int i{0};
	while (fscanf_s(File1, "%d", &num) != EOF)
	{ 
		flag = false;
		for (size_t n = 0; n < i; n++)
		{
			if (num == chisla[n])
			{
				flag = true;
			}
		}
		if (!flag)
		{
			chisla[i] = num;
			i++;
		}
	}
	for (size_t n = 0; n < i; n++)
	{
		fprintf_s(File2, "%d ", chisla[n]);
	}
	fclose(File1);
	fclose(File2);
	return 0;
}