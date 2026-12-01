#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

const int NUM_RINGS = 5;
vector<int> rods[3]; // Три стержня
int moveCount = 0;

// Функция для отрисовки текущего состояния башен
void drawTowers() {
    cout << "\nХод №" << moveCount << ":" << endl;
    for (int h = NUM_RINGS - 1; h >= 0; h--) {
        for (int r = 0; r < 3; r++) {
            // Если на стержне есть кольцо на этой высоте
            if (h < rods[r].size()) {
                int ringSize = rods[r][h];
                // Рисуем пробелы для центровки
                for (int i = 0; i < NUM_RINGS - ringSize; i++) cout << " ";
                // Рисуем кольцо из звездочек
                for (int i = 0; i < 2 * ringSize - 1; i++) cout << "*";
                for (int i = 0; i < NUM_RINGS - ringSize; i++) cout << " ";
            } else {
                // Пустое место (стержень)
                for (int i = 0; i < NUM_RINGS - 1; i++) cout << " ";
                cout << "|";
                for (int i = 0; i < NUM_RINGS - 1; i++) cout << " ";
            }
            cout << "  "; // Отступ между стержнями
        }
        cout << endl;
    }
    cout << "════════════════════════════════════" << endl;
    cout << "    A          B          C" << endl;
}

// Перемещение кольца в памяти и запуск отрисовки
void moveRing(int from, int to) {
    moveCount++;
    int ring = rods[from].back();
    rods[from].pop_back();
    rods[to].push_back(ring);
    
    char f = 'A' + from;
    char t = 'A' + to;
    cout << "Перемещаем кольцо " << ring << " со стержня " << f << " на " << t << endl;
    
    drawTowers();
    
    // Небольшая зауза, чтобы успеть рассмотреть анимацию
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

// Рекурсивная функция Ханойской башни
void hanoi(int n, int from, int to, int auxiliary) {
    if (n == 0) return;
    
    hanoi(n - 1, from, auxiliary, to);
    moveRing(from, to);
    hanoi(n - 1, auxiliary, to, from);
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Начальное состояние: все кольца на 1-м стержне (A)
    // 5 - самое большое кольцо снизу, 1 - самое маленькое сверху
    for (int i = NUM_RINGS; i >= 1; i--) {
        rods[0].push_back(i);
    }

    cout << "Исходное состояние:" << endl;
    drawTowers();
    cout << "Нажмите Enter, чтобы начать решение...";
    cin.get();

    // Запуск алгоритма: переместить 5 колец с 0 на 2, используя 1
    hanoi(NUM_RINGS, 0, 2, 1);

    cout << "\nЗадача решена за " << moveCount << " ходов!" << endl;

    return 0;
}
