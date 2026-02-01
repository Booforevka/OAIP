#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;char stroka[1000];
	if (fopen_s(&File1, "FileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	if (fopen_s(&File2, "FileB.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
	}
	int k, strokaschot{ 1 };
	cin >> k;
	while (fgets(stroka, sizeof(stroka), File1))
	{
		if (strokaschot >= k && strokaschot <= k+3)
		{
			fputs(stroka, File2);
			
		}
		strokaschot++;
	}
	fclose(File1);
	fclose(File2);
	return 0;
}