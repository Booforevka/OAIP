#include <iostream>
#include <Windows.h>
using namespace std;
int main() {

    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char str[1000];
    cin.getline(str, 1000);
    char word[256];
    int i = 0, j = 0;
    int start = 0;

    while (str[i] != '\0') {
        word[j] = str[i];
        if (str[i] == ' ') {
            j = 0;
            bool flag = true;
            for (int k = 0; k < start; k++)
            {
                if (word[j] == ' ') {
                    if (str[k] == ' ') {
                        flag = false;
                        break;
                    }
                    else {
                        while (str[k] != ' ' && str[k] != '\0') {
                            k++;
                        }
                    }
                }
                if (str[k] == word[j]) {//буква совпала проверяем следующую
                    j++;
                }
                else {
                    j = 0;
                    while (str[k] != ' ' && str[k] != '\0') {
                        k++;
                    }
                }
            }
            if (flag) {
                for (int k = 0; k < i - start; k++) {
                    cout << word[k];
                }
                cout << ' ';
            }
            start = i + 1;
            j = 0;
            i++;
        }
        else 
        {
            j++;
            i++;
        }
    }
    
}
