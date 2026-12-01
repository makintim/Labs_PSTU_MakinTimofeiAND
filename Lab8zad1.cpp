#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <clocale>

using namespace std;

const char FILE_NAME[] = "music_discs.dat";

struct MusicDisc {
    char name[50];       // название диска
    char author[50];     // автор или исполнитель
    int duration;        // продолжительность в минутах
    double price;        // цена
};

// Ввод одного диска
MusicDisc inputDisc() {
    MusicDisc disc{};

    cout << "Название диска: ";
    cin.ignore(1000, '\n');
    cin.getline(disc.name, 50);

    cout << "Автор или исполнитель: ";
    cin.getline(disc.author, 50);

    cout << "Продолжительность в минутах: ";
    cin >> disc.duration;

    cout << "Цена: ";
    cin >> disc.price;

    return disc;
}

// Вывод одного диска
void printDisc(const MusicDisc& disc, int number) {
    cout << "\nДиск №" << number << endl;
    cout << "Название: " << disc.name << endl;
    cout << "Автор: " << disc.author << endl;
    cout << "Продолжительность: " << disc.duration << " мин." << endl;
    cout << "Цена: " << fixed << setprecision(2)
         << disc.price << " руб." << endl;
}

// Формирование файла
bool createFile() {
    ofstream file(FILE_NAME, ios::binary | ios::trunc);

    if (!file) {
        cerr << "Ошибка: не удалось открыть файл для записи.\n";
        return false;
    }

    int n;
    cout << "Введите количество музыкальных дисков: ";
    cin >> n;

    if (n <= 0) {
        cerr << "Ошибка: количество дисков должно быть положительным.\n";
        return false;
    }

    for (int i = 0; i < n; ++i) {
        cout << "\nВвод диска №" << i + 1 << ":\n";

        MusicDisc disc = inputDisc();

        file.write(reinterpret_cast<const char*>(&disc),
                   sizeof(MusicDisc));

        if (!file) {
            cerr << "Ошибка записи в файл.\n";
            return false;
        }
    }

    file.close();
    return true;
}

// Чтение всех дисков из файла
bool readFile(MusicDisc*& discs, int& count) {
    ifstream file(FILE_NAME, ios::binary);

    if (!file) {
        cerr << "Ошибка: не удалось открыть файл для чтения.\n";
        return false;
    }

    file.seekg(0, ios::end);
    streamsize fileSize = file.tellg();
    file.seekg(0, ios::beg);

    if (fileSize % sizeof(MusicDisc) != 0) {
        cerr << "Ошибка: файл повреждён.\n";
        return false;
    }

    count = static_cast<int>(fileSize / sizeof(MusicDisc));

    if (count == 0) {
        discs = nullptr;
        file.close();
        return true;
    }

    discs = new MusicDisc[count];

    file.read(reinterpret_cast<char*>(discs),
              count * sizeof(MusicDisc));

    if (!file) {
        cerr << "Ошибка чтения файла.\n";
        delete[] discs;
        discs = nullptr;
        count = 0;
        return false;
    }

    file.close();
    return true;
}

// Запись массива дисков в файл
bool writeFile(const MusicDisc* discs, int count) {
    ofstream file(FILE_NAME, ios::binary | ios::trunc);

    if (!file) {
        cerr << "Ошибка: не удалось открыть файл для записи.\n";
        return false;
    }

    for (int i = 0; i < count; ++i) {
        file.write(reinterpret_cast<const char*>(&discs[i]),
                   sizeof(MusicDisc));

        if (!file) {
            cerr << "Ошибка записи в файл.\n";
            return false;
        }
    }

    file.close();
    return true;
}

// Вывод содержимого файла
void printFile() {
    MusicDisc* discs = nullptr;
    int count = 0;

    if (!readFile(discs, count)) {
        return;
    }

    if (count == 0) {
        cout << "\nФайл пуст.\n";
        delete[] discs;
        return;
    }

    cout << "\n========== Содержимое файла ==========\n";

    for (int i = 0; i < count; ++i) {
        printDisc(discs[i], i + 1);
    }

    cout << "======================================\n";

    delete[] discs;
}

// Удаление первого диска с заданной продолжительностью
void deleteFirstByDuration() {
    MusicDisc* discs = nullptr;
    int count = 0;

    if (!readFile(discs, count)) {
        return;
    }

    if (count == 0) {
        cout << "\nФайл пуст.Удалять нечего.\n";
        delete[] discs;
        return;
    }

    int requiredDuration;
    cout << "\nВведите продолжительность диска для удаления: ";
    cin >> requiredDuration;

    int deleteIndex = -1;

    for (int i = 0; i < count; ++i) {
        if (discs[i].duration == requiredDuration) {
            deleteIndex = i;
            break;
        }
    }

    if (deleteIndex == -1) {
        cout << "Диск с такой продолжительностью не найден.\n";
        delete[] discs;
        return;
    }

    MusicDisc* newDiscs = nullptr;

    if (count - 1 > 0) {
        newDiscs = new MusicDisc[count - 1];
    }

    int newIndex = 0;

    for (int i = 0; i < count; ++i) {
        if (i != deleteIndex) {
            newDiscs[newIndex] = discs[i];
            ++newIndex;
        }
    }

    if (writeFile(newDiscs, count - 1)) {
        cout << "Первый диск с продолжительностью "
             << requiredDuration << " минут удалён.\n";
    }

    delete[] discs;
    delete[] newDiscs;
}

// Добавление двух дисков после элемента с заданным номером
void addTwoAfterNumber() {
    MusicDisc* discs = nullptr;
    int count = 0;

    if (!readFile(discs, count)) {
        return;
    }

    int number;
    cout << "\nПосле какого номера добавить 2 диска? ";
    cin >> number;

    if (number < 1 || number > count) {
        cerr << "Ошибка: такого номера элемента нет.\n";
        delete[] discs;
        return;
    }

    MusicDisc disc1, disc2;

    cout << "\nВвод первого добавляемого диска:\n";
    disc1 = inputDisc();

    cout << "\nВвод второго добавляемого диска:\n";
    disc2 = inputDisc();

    MusicDisc* newDiscs = new MusicDisc[count + 2];

    int newIndex = 0;

    // Копируем элементы до указанного номера включительно
    for (int i = 0; i < number; ++i) {
        newDiscs[newIndex] = discs[i];
        ++newIndex;
    }

    // Вставляем два новых диска
    newDiscs[newIndex] = disc1;
    ++newIndex;

    newDiscs[newIndex] = disc2;
    ++newIndex;

    // Копируем оставшиеся элементы
    for (int i = number; i < count; ++i) {
        newDiscs[newIndex] = discs[i];
        ++newIndex;
    }

    if (writeFile(newDiscs, count + 2)) {
        cout << "\nДва диска успешно добавлены после элемента №"
             << number << ".\n";
    }

    delete[] discs;
    delete[] newDiscs;
}

int main() {
    setlocale(LC_ALL, "Russian");

    if (!createFile()) {
        return 1;
    }

    cout << "\nИсходный файл:\n";
    printFile();

    deleteFirstByDuration();

    cout << "\nФайл после удаления:\n";
    printFile();

    addTwoAfterNumber();

    cout << "\nФайл после добавления двух дисков:\n";
    printFile();

    return 0;
}