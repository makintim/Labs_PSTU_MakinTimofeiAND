#include <iostream>
#include <list>
using namespace std;

int main() {
    list<int> a = {10, 20, 30, 40};

    int index, k, x;

    cout << "Введите индекс: ";
    cin >> index;

    cout << "Введите количество элементов: ";
    cin >> k;

    if (index < 0 || index > a.size() || k < 0) {
        cout << "Неверные данные";
        return 0;
    }

    auto it = a.begin();
    advance(it, index);

    for (int i = 0; i < k; i++) {
        cout << "Введите элемент: ";
        cin >> x;

        it = a.insert(it, x);
        ++it;
    }

    for (int n : a)
        cout << n << " ";

    return 0;
}