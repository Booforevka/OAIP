#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
int randoma()
{
    return rand() % 100 - 50;
}
int fmin(int count, ...) {
    int* ptr = &count + 2;
    int min = *ptr;
    for (int i = 0; i < count; ++i) {
        int value = *ptr;
        printf_s("Число = %d ", *ptr);
        if (value < min) {
            min = value;
        }
        ptr += 2;
    }
    printf_s("\n");
    return min;
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(time(NULL));
    cout << "Минимум: " << fmin(5, randoma(), randoma(), randoma(), randoma(), randoma()) << endl; 
    cout << "Минимум: " << fmin(3, randoma(), randoma(), randoma(), randoma(), randoma()) << endl; 
    cout << "Минимум: " << fmin(10, randoma(), randoma(), randoma(), randoma(), randoma(), randoma(), randoma(), randoma(), randoma(), randoma() ) << endl;

    return 0;
}