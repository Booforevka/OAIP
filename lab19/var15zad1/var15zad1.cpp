#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;char stroka[1000];
	int n;
	if (fopen_s(&File1, "FileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
		return 1;
	}
	if (fopen_s(&File2, "FileB.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
		return 1;
	}
	float num;
	int k;
	cin >> k;
	fscanf_s(File1, "%d",&n);
	float** arr = new float* [n];
	for (size_t i = 0; i < n; i++)
	{
		arr[i] = new float[n];
	}
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			fscanf_s(File1, "%f", &num);
			arr[i][j] = num;
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		fprintf_s(File2, "%.2f ", arr[i][k-1]);
		fprintf_s(File2, "\n");
	}
	fclose(File1);
	fclose(File2);
	return 0;
}