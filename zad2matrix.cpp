#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    int n;
    cin >> n;

    int center = n / 2;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (abs(i - center) + abs(j - center) == center)
                cout << 1 << ' ';
            else
                cout << 0 << ' ';
        }
        cout << '\n';
    }

    return 0;
}