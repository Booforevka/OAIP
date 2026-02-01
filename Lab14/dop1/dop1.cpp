#include <iostream>
#include<time.h>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	srand(time(0));
	int n;
	cin >> n;
	int** A = new int* [2 * n];
	int temporary{ 0 };
	for (int i = 0; i < 2*n; i++)
	{
		A[i] = new int[2 * n];
	}
	for (int i = 0; i < 2*n; i++)
	{
		for (int p = 0; p < 2 * n; p++) {
			*(*(A + i) + p) = (rand() % 20) - 10;
		}
	}
	for (int i = 0; i < 2 * n; i++)
	{
		for (int p = 0; p < 2 * n; p++) {
			cout << *(*(A + i) + p) << " ";
		}
		cout<< endl;
	}
	cout << "Итоговая матрица" << endl;
		for (int p = 0; p < n; p++)
		{
			for (int k = 0;k < n;k++) {
				temporary= *(*(A + p + n) + k);
				*(*(A + p + n) + k) = *(*(A + p) + k + n);
				*(*(A + p) + k + n) = temporary;
				temporary = *(*(A + p) + k);
				*(*(A + p) + k) = *(*(A + p + n) + k + n);
				*(*(A + p + n) + k + n) = temporary;
			}
		}
		for (int i = 0; i < 2 * n; i++)
		{
			for (int p = 0; p < 2 * n; p++) {
				cout << *(*(A + i) + p) << " ";
			}
			cout << endl;
		}
}