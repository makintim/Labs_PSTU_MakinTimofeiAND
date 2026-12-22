#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x) {
    return 0.1 * x * x - x * log(x); // заданная функция
}

double df(double x) {
    return 0.2 * x - log(x) - 1; // производная
}

int main() {
    double a = 1.0, b = 2.0;
    double x = (a + b) / 2;
    double eps = 0.000001;
    double xn;

    do {
        xn = x - f(x) / df(x); //новое значение приближенное к корню
        cout << xn << endl;
        if (abs(xn - x) < eps) // условие выхода из цикла
            break;
        x = xn;
    } while (true);

    cout << fixed << setprecision(6); 
    cout << "Корень уравнения: " << xn << endl;

    return 0;
}