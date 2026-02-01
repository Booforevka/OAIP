#include<iostream>
#include<time.h>
#include<Windows.h>
using namespace std;
void vyvod(int n, float* arr)
{
	for (size_t i = 0; i < n; i++)
	{
		printf_s("%.2f ", *(arr + i));
	}
}
void random(int n, float* arr)
{
	srand(time(0));
for (int i = 0; i < n; i++) {
	if (i < 20) {
		arr[i] = -(rand() % 100 + 1) / 10.0;
	}
	else {
		arr[i] = (rand() % 100 + 1) / 10.0;
	}
}

for (int i = 0; i < n; i++)
{
	int j = rand() % n;
	swap(arr[i], arr[j]);
}
	vyvod(40, arr);
}
void randommatrix(int n, int** arr)
{
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			*(*(arr + i) + j) = rand() % 50;
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0;j < n;j++)
		{
			printf_s("%d ", *(*(arr + i) + j));
		}
		printf_s("\n");
	}
}
void newarr(int n, float* arr1)
{
	float sum{ 0 };
	int count{ 0 };
	for (size_t i = 0; i < 40; i++)
	{
		if (*(arr1 + i) > 0 && (i + 1)%2 == 0)
		{
			count++;
		}
	}
	float* arr2 = new float[count];
	for (size_t i = 0; i < 40; i++)
	{
		if (*(arr1 + i) < 0 && (i + 1) % 2 == 0)
		{
			*(arr2 + i) = *(arr1 + i);
		}
	}
	for (size_t i = 0; i < count; i++)
	{
		sum += (*(arr2 + i)) * (*(arr2 + i));
	}
	printf_s("\nИтоговая сумма = %.3f", sum);
}
void zad2(int n, int** arr)
{
	int min{ **(arr) },posx{**(arr)}, posy{ **(arr) };
	for (size_t i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (min > *(*(arr+i)+j))
			{
				min = *(*(arr + i) + j);
				posy = i;
				posx = j;
			}
		}
	}
	if (posx = posy)
	{
		printf_s("Минимальное значение = %d\n позициия x = %d\n позиция y = %d\n", min, posy+1, posx+1);
	}
}
int main()
{
	setlocale(LC_ALL, "rus");
	SetConsoleCP(1251);
	int k;
	printf_s("Введите желаемую операцию = ");
	scanf_s("%d", &k);
	switch (k)
	{
	case 1:
	{
		float* arrA = new float[20];
		random(40, arrA);
		newarr(40, arrA);
		delete[] arrA;
		break;
		break;
	}
	case 2:
	{
		int n;
		printf_s("Введите размер массива = ");
		scanf_s("%d", &n);
		int** arr = new int* [n];
		for (size_t i = 0; i < n; i++)
		{
			*(arr + i) = new int[n];
		}
		randommatrix(n, arr);
		zad2(n,arr);
		for (size_t i = 0; i < n; i++)
		{
			delete* (arr + i);
		}
		delete[] arr;
		break;
	}
	default:
	{ cout << "Ошибка" << endl; }
		break;
	}
	
}