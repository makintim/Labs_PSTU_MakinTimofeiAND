#include <iostream>
#include <vector>
#include <cmath>
#include <string>

using namespace std;

const int N = 8;
vector<int> board(N, -1); // Индекс - строка, значение - столбец
int step = 1;

// Красивый вывод координат в шахматном стиле (например, a1, b2)
string toChessNotation(int row, int col) {
    char letter = 'a' + col;
    int number = N - row;
    return string(1, letter) + to_string(number);
}

// Функция для отрисовки доски
void printBoard(const vector<int>& b) {
    cout << "\n   a b c d e f g h" << endl;
    for (int i = 0; i < N; i++) {
        cout << N - i << "  ";
        for (int j = 0; j < N; j++) {
            if (b[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << " " << N - i << endl;
    }
    cout << "   a b c d e f g h\n" << endl;
}

// Проверка: можно ли поставить ферзя в (row, col)
bool isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        // Проверка вертикали и диагоналей
        if (board[i] == col || abs(board[i] - col) == abs(i - row)) {
            return false;
        }
    }
    return true;
}

// Рекурсивная функция поиска с возвратом
bool solve(int row) {
    // Если дошли до 8 строки - решение найдено
    if (row == N) return true;

    for (int col = 0; col < N; col++) {
        cout << "[" << step++ << "] Пробуем поставить ферзя в " << toChessNotation(row, col) << "... ";

        if (isSafe(row, col)) {
            board[row] = col;
            cout << "Успешно! Переходим к строке " << row + 2 << "." << endl;

            if (solve(row + 1)) return true;

            // Если выполнение дошло сюда, значит впереди был тупик
            cout << "--- Тупик после " << toChessNotation(row, col) << ". Возвращаемся и пробуем другой вариант в строке " << row + 1 << "." << endl;
            board[row] = -1;
        } else {
            cout << "Нельзя (под боем)." << endl;
        }
    }
    return false;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== ЗАДАЧА О 8 ФЕРЗЯХ: ПОШАГОВЫЙ ПОИСК РЕШЕНИЯ ===" << endl;
    cout << "Алгоритм пытается ставить ферзей построчно (с 1 по 8)." << endl;
    cout << "Если в строке нет безопасных клеток, он делает шаг назад (Backtrack).\n" << endl;

    if (solve(0)) {
        cout << "\nРЕШЕНИЕ НАЙДЕНО!" << endl;
        printBoard(board);
        cout << "Координаты ферзей: ";
        for (int i = 0; i < N; i++) {
            cout << toChessNotation(i, board[i]) << " ";
        }
        cout << endl;
    } else {
        cout << "Решение не существует." << endl;
    }

    return 0;
}