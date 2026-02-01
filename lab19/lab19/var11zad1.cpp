	#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;
	int chisla[50], n{ 0 };
	if (fopen_s(&File1,"fileA.txt","r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "fileB.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	int num;
	
	while(fscanf_s(File1, "%d", &num) != EOF)
	{
		bool flag = true;
		for (size_t i = 0; i < n; i++)
		{
			if (chisla[i] ==  num)
			{
				flag = false;
				break;
			}
		}
		if (flag)
		{
			chisla[n] = num;
			fprintf_s(File2, "%d ", num);
			n++;
		}

	}
	fclose(File1);
	fclose(File2);
	return 0;
}