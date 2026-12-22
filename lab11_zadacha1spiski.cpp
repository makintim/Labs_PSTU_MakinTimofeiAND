#include <iostream>
#include <list>
using namespace std;

int main() {
    list<int> a = {10, 20, 30};

    int x;
    cout << "Введите элемент: ";
    cin >> x;

    a.push_front(x);

    for (int n : a)
        cout << n << " ";

    return 0;
}