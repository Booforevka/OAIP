#include <iostream>
#include <string>
using namespace std;
string perevodvdvoichku(int number) {
    string binary = "";
    if (number == 0) return "0";
    while (number > 0) {
        binary = to_string(number % 2) + binary;
        number /= 2;
    }
    return binary;
}

void convert(int n, ...) {
    int* ptr = &n;
    ptr += 2;
    for (int i = 0;i < n;i++,ptr+=2) {
        int number = *ptr;
        cout << "Десятичное =  " << number << " Двоичное = " << perevodvdvoichku(*ptr) << endl;
    }
}

int main() {
    setlocale(LC_ALL, "rus");
    convert(3,10,25,95);
    return 0;
}
