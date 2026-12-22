#include <iostream>
#include <list>
using namespace std;

int main() {
    list<int> a = {10, 20, 30, 40, 50, 60};

    int index, k;

    cout << "Введите индекс: ";
    cin >> index;

    cout << "Введите количество элементов: ";
    cin >> k;

    if (index < 0 || k < 0 || index > a.size() ||
        k > a.size() - index) {
        cout << "Неверные данные";
        return 0;
    }

    auto it1 = a.begin();
    advance(it1, index);

    auto it2 = it1;
    advance(it2, k);

    a.erase(it1, it2);

    for (int n : a)
        cout << n << " ";

    return 0;
}