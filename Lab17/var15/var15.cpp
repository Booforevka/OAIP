#include<iostream>
#include<time.h>
#include<Windows.h>
using namespace std;
void vyvod(int n, int** arr)
{
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0;j < n;j++)
		{
			printf_s("%d ", *(*(arr + i) + j));
		}
		printf_s("\n");
	}
}
void random(int n, int* arr)
{
	srand(time(NULL));
	for (int i = 0; i < n; i++) {
		if (i < n/2) {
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
void randommatrix(int n, int** arr)
{
	for (size_t i = 0; i < n; i++)
	{
		for (size_t j = 0; j < n; j++)
		{
			*(*(arr + i) + j) = rand() % 100 - 50;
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
void proverka(int n, int** arr)
{
	bool flag;
	int posy;
	flag = true;
	int j{ 0 };
	while(flag)
	{
		for (size_t i = 0; i < n; i++)
		{
			if (*(*(arr+i)+j) < 0)
			{
				flag = false;
				posy = i;
				break;
			}
		}
		j++;
	}
	if (!flag)
	{
		for (size_t j = 0; j < n; j++)
		{
			*(*(arr + j) + posy) = abs(*(*(arr + j) + posy));
		}
	}
	vyvod(n, arr);
	
}
int findkolvo(int n, int* arr)
{
	int min{ *(arr) }, pos{ 0 }, kolvo{ 0 };
	for (size_t i = 0; i < n; i++)
	{
		if (min > *(arr + i))
		{
			min = *(arr + i);
			pos = i;
		}
	}
	for (size_t i = pos+1; i < n; i++)
	{
		if (*(arr+i) < 0)
		{
			kolvo++;
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		cout << *(arr + i) << " ";
	}
	return kolvo;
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
		int n;
		printf_s("Введите размер массива = ");
		scanf_s("%d", &n);
		int* arr = new int[n];
		random(n, arr);
		printf_s("Количество чисел меньше нуля после минимального чмсла в массиве = %d", findkolvo(n,arr));
		delete[] arr;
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
		proverka(n, arr);

		break;


	}
	default:
	{ cout << "Ошибка" << endl; }
	break;
	}
}