#include <iostream>
#include <string>
using namespace std;

int main() {
    setlocale(LC_ALL, "ru");
    string s;
    string ss[100];
    getline(cin, s);
    int n = 0;
    int cl = 0;

    for (int i = 0; i <= s.size(); i++) {
        if (s[i] == ' ' || i == s.size()) {
            string s1 = "";
            for (int i1 = cl; i1 < i; i1++) {
                s1 += s[i1];
            }
            bool flag = false;
            for (int i1 = 0; i1 < n; i1++) {
                if (ss[i1] == s1) {
                    flag = true;
                    break;
                }
            }
            if (!flag) {
                ss[n] = s1;
                n++;
            }
            cl = i + 1;
        }
    }

    cout << "Исходное предложение: ";
    for (int i = 0; i < n; i++) {
        cout << ss[i] << " ";
    }
    cout << endl;

    return 0;
}