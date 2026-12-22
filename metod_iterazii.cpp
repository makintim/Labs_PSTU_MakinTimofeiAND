#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double a = 1.0, b = 2.0;
    double x = (a + b) / 2;
    double xn;
    double eps = 0.000001;

    do {
        xn = exp(0.1 * x) ; //преобразовали уравнение выразив X
        cout << xn << endl;
        if (abs(xn - x) < eps) // проверка точности вычисления 
            break;

        x = xn;
    } while (true);

    cout << fixed << setprecision(6);
    cout << "Корень уравнения: " << xn << endl;

    return 0;
}