#include <iostream>
#include <cstdio>
#include <string>
#include <vector>

using namespace std;

int countVowels(const string& s) {
    string vowels[] = {
        "а", "е", "ё", "и", "о", "у", "ы", "э", "ю", "я",
        "А", "Е", "Ё", "И", "О", "У", "Ы", "Э", "Ю", "Я"
    };

    int count = 0;

    for (int i = 0; i < s.length(); i++) {
        for (int j = 0; j < 20; j++) {
            if (s.compare(i, vowels[j].length(), vowels[j]) == 0) {
                count++;
            }
        }
    }

    return count;
}

int main() {
    FILE* F1 = fopen("F1.txt", "r");

    if (F1 == NULL) {
        cout << "Ошибка открытия файла F1.txt";
        return 1;
    }

    vector<string> lines;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), F1) != NULL) {
        lines.push_back(buffer);
    }

    fclose(F1);

    if (lines.empty()) {
        cout << "Файл пуст!";
        return 0;
    }

    int maxVowels = -1;
    int maxLine = 0;

    for (int i = 0; i < lines.size(); i++) {
        int vowels = countVowels(lines[i]);

        if (vowels > maxVowels) {
            maxVowels = vowels;
            maxLine = i;
        }
    }

    FILE* F2 = fopen("F2.txt", "w");

    if (F2 == NULL) {
        cout << "Ошибка создания файла F2.txt";
        return 1;
    }

    for (int i = 0; i < lines.size(); i++) {
        if (i != maxLine) {
            fputs(lines[i].c_str(), F2);
        }
    }

    fclose(F2);

    cout << "Номер строки с наибольшим количеством гласных: "
         << maxLine + 1 << endl;

    cout << "Количество гласных: " << maxVowels << endl;
    cout << "Остальные строки записаны в F2.txt" << endl;

    return 0;
}