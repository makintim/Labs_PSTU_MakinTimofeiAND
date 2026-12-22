#include <iostream>

// Объявляем структуру Advertising
struct Advertising {
    int adsShown;            // a) Сколько объявлений показано посетителям
    double clickPercentage;  // b) Сколько процентов посетителей нажали на объявление
    double earningsPerClick; // c) Сколько вы заработали в среднем за каждое нажатие
};

int main() {
    Advertising ad;

    // Ввод данных пользователем
    std::cout << "Введите количество показанных объявлений: ";
    std::cin >> ad.adsShown;

    std::cout << "Введите процент кликов (от 0 до 100): ";
    std::cin >> ad.clickPercentage;

    std::cout << "Введите средний доход за один клик: ";
    std::cin >> ad.earningsPerClick;

    // Расчет дохода
    // Формула: (Количество показов) * (Процент кликов / 100) * (Доход за клик)
    double totalEarnings = ad.adsShown * (ad.clickPercentage / 100.0) * ad.earningsPerClick;

    // Вывод результата
    std::cout << "\nОбщий доход от рекламы: " << totalEarnings << std::endl;

    return 0;
}
