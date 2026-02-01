#include<iostream>
using namespace std;
void vyvod(int** arr, int n)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0;j < n;j++)
		{
			cout << *(*(arr + i) + j) << " ";
		}
		cout << endl;
	}
}
int main()
{
	setlocale(LC_ALL, "rus");
	int n;
	printf_s("¬ведите кол-во строк = ");
	cin >> n;
	int** arr = new int* [n];
	for (int i = 0; i < n; i++) // создаЄм двумерный массив
	{
		*(arr + i) = new int[n];
	}
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			*(*(arr + i) + j) = (i + j) % n + 1;
		}
	}
	vyvod(arr, n);
	for (int i = 0; i < n; i++)
	{
		delete[] arr[i];
	}
	delete[] arr;
}