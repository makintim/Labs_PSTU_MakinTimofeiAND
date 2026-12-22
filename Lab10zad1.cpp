#include <iostream>
#include <iomanip>

using namespace std;

// Функция для вывода матрицы
void printMatrix(int** matrix, int rows, int cols) {
    if (rows == 0) {
        cout << "Матрица пуста!" << endl;
        return;
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout << setw(4) << matrix[i][j];
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int rows, cols, target;
    cout << "Введите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> cols;

    // 1. Выделение памяти под двумерный массив
    int** matrix = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        matrix[i] = new int[cols];
    }

    // 2. Заполнение массива пользователем
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cin >> matrix[i][j];
        }
    }

    cout << "\nИсходная матрица:" << endl;
    printMatrix(matrix, rows, cols);

    cout << "\nВведите число для поиска (строки с ним будут удалены): ";
    cin >> target;

    // 3. Логика удаления строк
    // Сначала определим, какие строки НЕ содержат число
    bool* keepRow = new bool[rows];
    int newRowsCount = 0;

    for (int i = 0; i < rows; ++i) {
        bool found = false;
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == target) {
                found = true;
                break;
            }
        }
        if (!found) {
            keepRow[i] = true;
            newRowsCount++;
        } else {
            keepRow[i] = false;
        }
    }

    // 4. Формирование новой матрицы без «плохих» строк
    if (newRowsCount < rows) {
        int** newMatrix = new int*[newRowsCount];
        int currentNewRow = 0;

        for (int i = 0; i < rows; ++i) {
            if (keepRow[i]) {
                newMatrix[currentNewRow] = matrix[i]; // Переносим указатель на строку
                currentNewRow++;
            } else {
                delete[] matrix[i]; // Удаляем память только удаляемой строки
            }
        }

        delete[] matrix;     // Удаляем старый массив указателей
        matrix = newMatrix;  // Перенаправляем на новый
        rows = newRowsCount;
    }

    cout << "\nМатрица после удаления строк:" << endl;
    printMatrix(matrix, rows, cols);

    // 5. Освобождение памяти
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] keepRow;

    return 0;
}