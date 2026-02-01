#include <iostream>
#include <string>
#include <fstream>
#include <Windows.h>

using namespace std;

void obrabotka()
{
    ifstream fin("FileA.txt");
    if (!fin) {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    string buff;
    string minword, maxword;
    int mincount = INT_MAX, maxcount = 0;

    // Читаем первую строку
    if (getline(fin, buff)) {
        string word = "";
        int countl = 0;
        for (char c : buff) {
            if (isalpha(c)) {
                word += c;
                countl++;
            }
            else if (c == ' ' && !word.empty()) {
                if (countl < mincount) {
                    mincount = countl;
                    minword = word;
                }
                countl = 0;
                word = "";
            }
        }
        if (!word.empty() && countl < mincount) {
            minword = word;
        }
    }

    // Читаем вторую строку
    if (getline(fin, buff)) {
        string word = "";
        int countl = 0;
        for (char c : buff) {
            if (isalpha(c)) {
                word += c;
                countl++;
            }
            else if (c == ' ' && !word.empty()) {
                if (countl > maxcount) {
                    maxcount = countl;
                    maxword = word;
                }
                word = "";
                countl = 0;
            }
        }
        if (!word.empty() && countl > maxcount) {
            maxword = word;
        }
    }

    cout << minword << endl;
    cout << maxword << endl;

    fin.close();
}

int main()
{
    setlocale(LC_ALL, "rus");

    ofstream fout("FileA.txt");
    if (!fout) {
        cout << "Ошибка открытия файла!" << endl;
        return 1;
    }

    string buff;
    for (size_t i = 0; i < 2; i++) {
        getline(cin, buff);
        fout << buff << endl;
    }
    fout.close();

    obrabotka();

    return 0;
}
