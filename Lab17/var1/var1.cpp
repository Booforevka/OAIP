#include<iostream>
#include<time.h>
#include<Windows.h>
using namespace std;
int** obrazovanieatrix(int n, int** arr)
{
	arr = new int* [n];
	for (size_t i = 0; i < n; i++)
	{
		*(arr + i) = new int[n];
	}
	return arr;
}
void vyvodmatrix(int n, int** arr)
{
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0;j < n;j++)
		{
			printf_s("%d ", *(*(arr + i) + j));
		}
		printf_s("\n");
	}
	printf_s("\n");
}
void randommatrix(int n, int** arr,int** arr2)
{
	srand(time(NULL));
	for (int i = 0; i < n; i++) 
	{
		for (size_t j = 0; j < n; j++)
		{
			arr[i][j] = (rand() % 5 + 1);
		}
	}
	for (int i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			arr2[i][j] = (rand() % 5 + 1);
		}
	}
	vyvodmatrix(n, arr);
	vyvodmatrix(n, arr2);
}
void vyvod(int n, int* arr)
{
	for (size_t i = 0; i < n; i++)
	{
		printf_s("%d ", *(arr + i));
	}
	printf_s("\n");
}
void random(int n, int* arr)
{
	srand(time(NULL));
	for (int i = 0; i < n; i++) {
		if (i < n / 2) {
			arr[i] = -(rand() % 100 + 1);
		}
		else {
			arr[i] = (rand() % 100 + 1);
		}
	}
	for (int i = 0; i < n; i++)
	{
		int j = rand() % n;
		swap(arr[i], arr[j]);
	}
}
int zad1(int n, int* arr)
{
	int max{ *(arr) }, min{ *(arr) }, pos1{ 0 }, pos2{ 0 }, sum = 0;
	for (size_t i = 0; i < n; i++)
	{
		if (max < *(arr + i))
		{
			max = *(arr + i);
			pos1 = i;
		}
		if (min >= *(arr + i))
		{
			min = *(arr + i);
			pos2 = i;
		}
	}
	if (pos1 <pos2)
	{
		while (pos1 +1 < pos2)
		{
			pos1++;
			sum += *(arr + pos1);
		}
	}
	else
	{
		while (pos2 + 1 < pos1)
		{
			pos2++;
			sum += *(arr + pos2);
		}
	}
	printf_s("Min = %d, max = %d \n", min, max);
	vyvod(n, arr);
	return sum;
}
int** zad2(int n, int** arr,int** arr2,int** arrc)
{

	bool flag = true;
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			if (*(*(arr+i)+j) < 0)
			{
				flag = false;
				break;
			}
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			if (*(*(arr2 + i) + j) < 0)
			{
				flag = false;
				break;
			}
		}
	}
	for (int i = 0; i < n; ++i) 
	{
		for (int j = 0; j < n; ++j) 
		{
			*(*(arrc + i) + j) = 0;
			for (int k = 0; k < n; ++k) 
			{
				*(*(arrc + i) + j) += (*(*(arr + i) + k)) * (*(*(arr2 + k) + j));
			}
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		delete* (arr + i);
	}
	delete[] arr;
	for (size_t i = 0; i < n; i++)
	{
		delete* (arr2 + i);
	}
	delete[] arr2;
	arr = arrc;
	return arr;
}
int main()
{
	setlocale(LC_ALL, "rus");
	SetConsoleCP(1251);
	int k;
	printf_s("¬ведите желаемую операцию = ");
	scanf_s("%d", &k);
	switch (k)
	{
	case 1: 
	{
		int n;
		printf_s("¬ведите размер массива = ");
		scanf_s("%d", &n);
		int* arr = new int[n];
		random(n, arr);
		printf_s("—умма чисел между макс и мин = %d ", zad1(n, arr));
		delete[] arr;
		break;

	}
	case 2:
	{
		int n;
		printf_s("¬ведите размер массива = ");
		scanf_s("%d", &n);
		int** arr = nullptr;
		int** arr2 = nullptr;
		int** arrc = nullptr;
		arr = obrazovanieatrix(n, arr);
		arr2 = obrazovanieatrix(n, arr2);
		arrc = obrazovanieatrix(n, arrc);
		randommatrix(n, arr,arr2);
		vyvodmatrix(n, zad2(n, arr, arr2, arrc));
		break;
	}
	default:
	{ cout << "ќшибка" << endl;break;}
	
	}
}

