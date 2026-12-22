#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

struct Employee {
    std::string fio;      // ФИО работника
    int days = 0;         // отработанные дни
    double pay_per_day = 0.0; // оплата за день
    double bonus = 0.0;       // премия

    double salary() const {
        return days * pay_per_day + bonus;
    }
};

int main() {
    std::cout << "Введите количество сотрудников: ";
    int n;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Неверное количество.\n";
        return 1;
    }

    std::vector<Employee> emps;
    emps.reserve(n);

    std::string tmp;
    std::getline(std::cin, tmp); // съесть остаток строки после числа

    for (int i = 0; i < n; ++i) {
        Employee e;
        std::cout << "\nСотрудник #" << (i + 1) << "\n";

        std::cout << "ФИО: ";
        std::getline(std::cin, e.fio);

        std::cout << "Отработанные дни (целое число): ";
        while (!(std::cin >> e.days) || e.days < 0) {
            std::cin.clear();
            std::getline(std::cin, tmp);
            std::cout << "Ошибка. Введите неотрицательное целое число для дней: ";
        }

        std::cout << "Оплата за день (число): ";
        while (!(std::cin >> e.pay_per_day) || e.pay_per_day < 0) {
            std::cin.clear();
            std::getline(std::cin, tmp);
            std::cout << "Ошибка. Введите неотрицательное число для оплаты за день: ";
        }

        std::cout << "Премия (число): ";
        while (!(std::cin >> e.bonus) || e.bonus < 0) {
            std::cin.clear();
            std::getline(std::cin, tmp);
            std::cout << "Ошибка. Введите неотрицательное число для премии: ";
        }

        std::getline(std::cin, tmp); // съесть остаток строки перед следующим вводом
        emps.push_back(e);
    }

    std::cout << "\nРезультаты:\n";
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < emps.size(); ++i) {
        const auto &e = emps[i];
        std::cout << (i + 1) << ". " << e.fio
                  << " -> Заработная плата: " << e.salary() << "\n";
    }

    return 0;
}