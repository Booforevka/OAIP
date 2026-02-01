#include<iostream>
#include<cstring>
#include<string>
using namespace std;

int main()
{
	char stroka1[10000], stroka2[100]{};
	cin.getline(stroka1, 10000);
	int n = strlen(stroka1);
	int j = 0;
	for (int i{1};i <= n ; i++)
	{
		if (stroka1[i] == ' ' && stroka1[i] != '\0')
		{
			stroka2[j] = stroka1[i - 1];
			j++;
		}
	}
	cout << stroka2;
}