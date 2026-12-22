#include <iostream>
#include <list>
#include <algorithm>
using namespace std;

int main() {
    list<int> a = {10, 20, 30, 40};

    int x, value;
    cout << "Введите новый элемент: ";
    cin >> x;

    cout << "После какого элемента добавить: ";
    cin >> value;

    auto it = find(a.begin(), a.end(), value);

    if (it != a.end()) {
        ++it;
        a.insert(it, x);
    }
    else {
        cout << "Элемент не найден";
        return 0;
    }

    for (int n : a)
        cout << n << " ";

    return 0;
}