#include <iostream>

using namespace std;

int main() {
    int n;

    std::cout << "Введите нечётное количество звёздочек в основании: ";
    std::cin >> n;

    if (n <= 0 || n % 2 == 0) {
        std::cout << "Количество звёздочек должно быть положительным и нечётным." << std::endl;
        return 0;
    }

    int height = (n + 1) / 2;

    for (int i = 1; i <= height; i++) {
        // Вывод пробелов перед звёздочками
        for (int j = 1; j <= height - i; j++) {
            std::cout << " ";
        }

        // Вывод звёздочек
        for (int j = 1; j <= 2 * i - 1; j++) {
            std::cout << "*";
        }

        std::cout << endl;
    }
    return 0;
}