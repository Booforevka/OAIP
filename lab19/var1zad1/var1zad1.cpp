#include<stdio.h>
#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	FILE* File1 = nullptr;
	FILE* File2 = nullptr;
	FILE* File3 = nullptr;
	if (fopen_s(&File1, "FileA.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
		return 1;
	}
	if (fopen_s(&File2, "FileB.txt", "r") != 0)
	{
		cerr << "Ошибка открытия файла";
		return 1;
	}
	if (fopen_s(&File3, "FileC.txt", "w") != 0)
	{
		cerr << "Ошибка открытия файла";
		return 1;
	}
	int str1{ 1 }, str2{ 1 }, col1, col2;
	float num;
	fscanf_s(File1, "%d", &col1);
	while (fscanf_s(File1,"%f",&num) != EOF) {
		str1++;
	}
	str1 = str1 / col1;
	fscanf_s(File2, "%d", &col2);
	while (fscanf_s(File2, "%f", &num) != EOF) {
		str2++;
	}
	str2= str2/col2;
	float** arr1 = new float* [str1];
	for (size_t i = 0; i < str1; i++)
	{
		arr1[i] = new float[col1];
	}
	float** arr2 = new float* [str2];
	for (size_t i = 0; i < str2; i++)
	{
		arr2[i] = new float[col2];
	}
	rewind(File1);
	fscanf_s(File1, "%d", &col1);
	for (size_t i = 0; i < str1; i++)
	{
		for (size_t j = 0; j < col1; j++)
		{
			fscanf_s(File1, "%f", &num);
			arr1[i][j] = num;
		}
	}rewind(File2);
	fscanf_s(File2, "%d", &col2);
	for (size_t i = 0; i < str2; i++)
	{
		for (size_t j = 0; j < col2; j++)
		{
			fscanf_s(File2, "%f", &num);
			arr2[i][j] = num;
		}
	}
	if (col1 == str2)
	{
		float** arr3 = new float* [str2];
		for (size_t i = 0; i < str2; i++)
		{
			arr3[i] = new float[col1];
		}
		for (int i = 0; i < str2; ++i)
		{
			for (int j = 0; j < col1; ++j)
			{
				*(*(arr3 + i) + j) = 0;
				for (int k = 0; k < str2; ++k)
				{
					*(*(arr3 + i) + j) += (*(*(arr1 + i) + k)) * (*(*(arr2 + k) + j));
				}
			}
		}
		for (size_t i = 0; i < str1; i++)
		{
			for (size_t j = 0; j < col2; j++)
			{
				fprintf_s(File3, "%.1f ", arr3[i][j]);
			}
			fprintf_s(File3, "\n");
		}
	}

	fclose(File1);
	fclose(File2);
	fclose(File3);

	return 0;
}