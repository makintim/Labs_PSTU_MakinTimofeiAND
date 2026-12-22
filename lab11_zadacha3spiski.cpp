#include <iostream>
#include <list>
using namespace std;

int main() {
    list<int> a = {10, 20, 30, 40};

    int x, index;
    cout << "Введите элемент: ";
    cin >> x;

    cout << "Введите индекс: ";
    cin >> index;

    if (index < 0 || index > a.size()) {
        cout << "Неверный индекс";
        return 0;
    }

    auto it = a.begin();

    advance(it, index);
    a.insert(it, x);

    for (int n : a)
        cout << n << " ";

    return 0;
}