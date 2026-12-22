#include <iostream>
using namespace std;

int main() {
    int n;
    int S = 0;

    cout << "Введите n: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        S += i * (i + 1);
    }

    cout << "Сумма = " << S << endl;

    return 0;
}