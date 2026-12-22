#include <iostream>
#include <cstdarg>
using namespace std;

// Функция поиска максимального элемента
int findMax(int count, ...)
{
    va_list args;
    va_start(args, count);

    int maxElement = va_arg(args, int);

    for (int i = 1; i < count; i++)
    {
        int number = va_arg(args, int);

        if (number > maxElement)
        {
            maxElement = number;
        }
    }

    va_end(args);

    return maxElement;
}

int main()
{
    cout << "Максимум: "
         << findMax(5, 10, 25, 7, 40, 15) << endl;

    cout << "Максимум: "
         << findMax(3, 100, 50, 75) << endl;

    cout << "Максимум: "
         << findMax(-4, 5, -2, -10, -1) << endl;

    return 0;
}