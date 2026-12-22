#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Исходная функция: 0.1 * x^2 - x * ln(x)
double equation(double x) {
    return 0.1 * x * x - x * log(x);
}

// Функция метода половинного деления
// double (*f)(double) — указатель на функцию, принимающую double и возвращающую double
double bisection(double (*f)(double), double a, double b, double eps) {
    // Проверка условия существования корня на отрезке (разные знаки на концах)
    if (f(a) * f(b) >= 0) {
        cout << "Ошибка: на концах отрезка функция должна иметь разные знаки." << endl;
        return NAN;
    }

    double c = a;
    while ((b - a) / 2.0 > eps) {
        c = (a + b) / 2.0; // Находим середину отрезка

        if (f(c) == 0.0) {
            break; // Найдено точное значение корня
        }
        else if (f(a) * f(c) < 0) {
            b = c; // Корень в левой половине [a; c]
        }
        else {
            a = c; // Корень в правой половине [c; b]
        }
    cout << (a + b) / 2.0 << endl;
    }
    return (a + b) / 2.0;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a = 1.0;       // Левая граница отрезка
    double b = 2.0;       // Правая граница отрезка
    double eps = 1e-5;    // Точность вычислений (0.00001)

    // Передаем имя функции equation как указатель в метод bisection
    double root = bisection(equation, a, b, eps);
    

    if (!isnan(root)) {
        cout << fixed << setprecision(4);
        cout << "Найденный корень: " << root << endl;
    }

    return 0;
}