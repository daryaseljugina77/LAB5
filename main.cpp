#include "WorldMap.h"
#include <iostream>
#include <string>
#include <sstream>
#include <exception>
#include <limits>

using namespace std;

bool readNumber(const string& message, int& number,
                int minValue, int maxValue) {
    string line;

    while (true) {
        cout << message;

        if (!getline(cin, line)) {
            return false;
        }

        istringstream input(line);
        char extra;

        if (!(input >> number) || (input >> extra)) {
            cout << "Ошибка: необходимо ввести целое число." << endl;
            continue;
        }

        if (number < minValue || number > maxValue) {
            cout << "Ошибка: допустимый диапазон от "
                 << minValue << " до " << maxValue << "." << endl;
            continue;
        }

        return true;
    }
}

int main() {
    int choice;

    cout << "ГЕНЕРАЦИЯ КАРТЫ МИРА" << endl;

    while (true) {
        cout << "\n1. Сгенерировать карту" << endl;
        cout << "2. Выход" << endl;

        if (!readNumber("Выберите действие: ", choice, 1, 2)) {
            break;
        }

        if (choice == 2) {
            break;
        }

        int width;
        int height;
        int seed;

        if (!readNumber("Введите ширину карты (1-200): ",
                        width, 1, 200)) {
            break;
        }

        if (!readNumber("Введите высоту карты (1-200): ",
                        height, 1, 200)) {
            break;
        }

        if (!readNumber("Введите начальное значение генерации: ",
                        seed, 0, numeric_limits<int>::max())) {
            break;
        }

        try {
            WorldMap map(width, height);

            map.generate(static_cast<unsigned int>(seed));
            map.print();
        }
        catch (const exception&) {
            cout << "Ошибка при создании карты." << endl;
        }
    }

    cout << "Работа программы завершена." << endl;

    return 0;
}
