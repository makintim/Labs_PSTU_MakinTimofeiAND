#include <iostream>
#include <cstdarg>
#include <string>
#include <algorithm>

using namespace std;

// Функция для перевода одного числа из 10-й в 8-ю систему
string decimalToOctal(int num) {
    if (num == 0) return "0";
    
    string octal = "";
    bool isNegative = false;
    
    if (num < 0) {
        isNegative = true;
        num = -num;
    }
    
    while (num > 0) {
        octal += to_string(num % 8);
        num /= 8;
    }
    
    if (isNegative) octal += "-";
    
    reverse(octal.begin(), octal.end());
    return octal;
}

// Функция с переменным числом параметров
// count - количество чисел для перевода
void printOctalNumbers(int count, ...) {
    va_list args;
    va_start(args, count); // Инициализация списка аргументов
    
    cout << "Перевод " << count << " чисел в восьмеричную систему:" << endl;
    
    for (int i = 0; i < count; ++i) {
        int num = va_arg(args, int); // Получение следующего аргумента типа int
        cout << num << " (10) = " << decimalToOctal(num) << " (8)" << endl;
    }
    
    va_end(args); // Очистка списка аргументов
    cout << "------------------------------------------" << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Вызов 1: 3 параметра
    printOctalNumbers(3, 10, 25, 100);

    // Вызов 2: 5 параметров
    printOctalNumbers(5, 7, 8, 63, 64, 511);

    // Вызов 3: 8 параметров
    printOctalNumbers(8, 1, 2, 3, 4, 5, 15, 16, 1024);

    return 0;
}
