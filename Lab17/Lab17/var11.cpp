#include<iostream>
#include<Windows.h>
#include<time.h>
using namespace std;
void random(int n,int** arr)
{
	srand(time(NULL));
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			*(*(arr + i) + j) = (rand() % 101) - 25;
		}
	}
}
void inarr(int* arr,int n)
{
	for (size_t i = 0; i < n; i++)
	{
		cin >> *(arr + i);
	}
}
void vyvod(int* arr, int n)
{
	for (size_t i = 0; i < n; i++)
	{
		cout << *(arr + i) << " ";
	}
}
void matrix(int** arr, int n)
{
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			cout << *(*(arr + i) + j) << " ";
		}
		cout << endl;
	}
}
void replace(int n)
{
	int* arr = new int[n];
	int j{ 0 };
	inarr(arr, n);
	for (size_t i = 0; i < n; i++)
	{
		if (*(arr + i) % 2 == 0)
			*(arr + j++) = *(arr + i);
	}
	int* newarr = new int[j + 1];
	for (size_t i = 0; i < j + 1; i++)
	{
		*(newarr + i) = *(arr + i);
	}
	n = j;
	vyvod(arr, n);

}
void zad2(int n, int** arr)
{
	bool flag;
	int sum{ 0 };
	matrix(arr, n);
	for (size_t i = 0; i < n; i++)
	{
		flag = true;
		for (size_t j = 0; j < n; j++)
		{
			if (*(*(arr+i)+j) < 0)
			{
				flag = 0;
				break;
			}
		}
		for (size_t j = 0; j < n; j++)
		{
			if (flag) {
				sum += *(*(arr + i) + j);
			}
		}
	}
	cout << sum;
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
		replace(n);
		break;
	}case 2:
	{
		int n;
		printf_s("¬ведите размер массива = ");
		scanf_s("%d", &n);
		int** arr2 = new int* [n];
		for (size_t i = 0; i < n; i++)
		{
			*(arr2 + i) = new int[n];
		}
		random(n, arr2);
		zad2(n, arr2);
		for (size_t i = 0; i < n; i++)
		{
			delete* (arr2 + i);
		}
		delete[] arr2;
		break;
	}
	default:
	{
		cout << "ќшибка";
		break;
	}
	}
	return 0;
}
