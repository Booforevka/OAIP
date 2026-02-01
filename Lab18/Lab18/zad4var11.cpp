#include<iostream>
#include<stdio.h>
#include<cmath>
using namespace std;
double const eps = 0.001;
double f1(double x)
{
    return exp(x) + (2 * (x * x)) - 3;
}
double f2(double x)
{
	return (x * x * x) + 3;
}
double f3(double x)
{
    return 5 * x - 1 + (x * x * x);
}
double f4(double x)
{
    return (x * x + 1) / x;
}
double f5(double x)
{
    return (x * x * x) + x - 2;
}
double f6(double x)
{
    return sin(x) + 0.3;
}
double f7(double x)
{
    return (x * x) + 4 * x - 2;
}
double f8(double x)
{
    return sin(x) + 0.1;
}
double findkoren(double (*func)(double), double a, double b)
{
    double c;
    while ((b - a) / 2.0 > eps) {
        c = (a + b) / 2.0;
        if (func(a) * func(c) < 0.0) {
            b = c;
        }
        else {
            a = c;
        }
    }
    return (a + b) / 2.0;
}
int main()
{
    setlocale(LC_ALL, "rus");
    float a1, b1;
    cin >> a1 >> b1;
	printf_s("Введите интервал для 1 функции = %.1f %.1f\n", a1, b1);
    double koren = findkoren(f1, a1, b1);
    printf_s("Корень exp(x) + 2(x^2) - 3 = %f\n", koren);
    printf_s("Введите интервал для 2 функции = %.1f %.1f\n", a1, b1);
    koren = findkoren(f2, a1, b1);
    printf_s("Корень (x^3) + 3 = %f\n", koren);
    printf_s("Введите интервал для 3 функции = %.1f %.1f\n", a1, b1);
    koren = findkoren(f3, a1, b1);
    printf_s("Корень 5x - 1 + (x^3) = %f\n", koren);
    printf_s("Введите интервал для 4 функции = %.1f %.1f\n", a1, b1);
    koren = findkoren(f4, a1, b1);
    printf_s("Корень (x^2 + 1) / x = %f\n", koren);
    printf_s("Введите интервал для 5 функции = %.1f %.1f\n", a1, b1);
    koren = findkoren(f5, a1, b1);
    printf_s("Корень (x^3) + x - 2 = %f\n", koren);
    printf_s("Введите интервал для 6 функции = %.1f %.1f\n", a1, b1);
    koren = findkoren(f6, a1, b1);
    printf_s("Корень sin(x) + 0,3 = %f\n", koren);
    printf_s("Введите интервал для 7 функции %.1f %.1f\n", a1, b1);
    koren = findkoren(f7, a1, b1);
    printf_s("Корень x^2 + 4x – 2 = %f\n", koren);
    printf_s("Интервал для 8 функции = %.1f %.1f\n",a1,b1);
    koren = findkoren(f8, a1, b1);
    printf_s("Корень sin(x) + 0,1 = %f\n", koren);
    return 0;
}
