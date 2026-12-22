#include <iostream>
#include <list>
using namespace std;
int main() {
    list<int> a = {5, 2, 8, 1, 4};
    cout << "Исходный список: ";
    for (int x : a)
        cout << x << " ";
    cout << endl << endl;
    list<int> sorted;
    for (int x : a) {
        auto it = sorted.begin();
        cout << "Вставляем число: " << x << endl;
        while (it != sorted.end() && *it < x) {
            cout << "  " << *it << " < " << x
                 << " -> перемещаемся вправо" << endl;
            ++it;
        }
        sorted.insert(it, x);
        cout << "Список после вставки: ";
        for (int n : sorted)
            cout << n << " ";
        cout << endl << endl;
    }
    cout << "Отсортированный список: ";
    for (int x : sorted)
        cout << x << " ";
    cout << endl;
    return 0;
}