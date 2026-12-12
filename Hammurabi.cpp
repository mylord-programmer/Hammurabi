#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <random>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <windows.h>

using namespace std;

struct Game {
    int year = 1;
    int people = 100;
    double grain = 2800;
    int land = 1000;
    int price = 0;
    int starved = 0;
    int arrived = 0;
    int yield = 0;
    int harvest = 0;
    int rats = 0;
    bool plague = false;
    double sumPercent = 0;
};

int randomInt(int from, int to) {
    static mt19937 generator(random_device{}());
    uniform_int_distribution<int> distribution(from, to);
    return distribution(generator);
}

int readInt(const string& question, int minValue, int maxValue) {
    while (true) {
        cout << question;
        string line;
        if (!getline(cin, line)) {
            exit(0);
        }
        istringstream input(line);
        int number;
        char extra;
        if (input >> number && !(input >> extra) &&
            number >= minValue && number <= maxValue) {
            return number;
        }
        cout << "Некорректный ввод. Попробуйте еще раз.\n";
    }
}

bool saveGame(const Game& g) {
    ofstream file("save.txt");
    file.precision(17);
    file << g.year << ' ' << g.people << ' ' << g.grain << ' '
         << g.land << ' ' << g.price << '\n';
    file << g.starved << ' ' << g.arrived << ' ' << g.yield << ' '
         << g.harvest << ' ' << g.rats << ' ' << g.plague << ' '
         << g.sumPercent << '\n';
    file.close();
    return !file.fail();
}

bool loadGame(Game& g) {
    ifstream file("save.txt");
    if (!(file >> g.year >> g.people >> g.grain >> g.land >> g.price
               >> g.starved >> g.arrived >> g.yield >> g.harvest
               >> g.rats >> g.plague >> g.sumPercent)) {
        return false;
    }
    return g.year >= 1 && g.year <= 10 && g.people > 0 &&
           g.grain >= 0 && g.land >= 0 && g.price >= 17 && g.price <= 26;
}

void showCity(const Game& g) {
    if (g.starved > 0) {
        cout << "Умерло от голода: " << g.starved << '\n';
    }
    if (g.arrived > 0) {
        cout << "Прибыло жителей: " << g.arrived << '\n';
    }
    cout << "Чума: " << (g.plague ? "да" : "нет") << '\n';
    cout << "Население: " << g.people << '\n';
    cout << "Собрано пшеницы: " << g.harvest << " (с акра: " << g.yield << ")\n";
    cout << "Крысы съели: " << g.rats << '\n';
    cout << "Пшеница в амбаре: " << g.grain << '\n';
    cout << "Земля: " << g.land << " акров\n";
}

bool playYear(Game& g) {
    int buy = readInt("Сколько акров купить? ", 0, int(g.grain / g.price));
    g.land += buy;
    g.grain -= buy * g.price;

    int sell = readInt("Сколько акров продать? ", 0, g.land);
    g.land -= sell;
    g.grain += sell * g.price;

    int food = readInt("Сколько бушелей отдать на еду? ", 0, int(g.grain));
    g.grain -= food;

    int maxPlant = min(g.land, min(g.people * 10, int(g.grain * 2)));
    int plant = readInt("Сколько акров засеять? ", 0, maxPlant);
    g.grain -= plant * 0.5;

    g.yield = randomInt(1, 6);
    g.harvest = plant * g.yield;
    g.grain += g.harvest;

    g.rats = randomInt(0, int(g.grain * 0.07));
    g.grain -= g.rats;

    g.starved = max(0, g.people - food / 20);
    double percent = g.starved * 100.0 / g.people;
    g.sumPercent += percent;
    g.people -= g.starved;

    g.arrived = 0;
    g.plague = false;
    if (percent > 45 || g.people == 0) {
        return false;
    }

    g.arrived = int(g.starved / 2.0 + (5 - g.yield) * g.grain / 600 + 1);
    g.arrived = max(0, min(50, g.arrived));
    g.people += g.arrived;

    g.plague = randomInt(1, 100) <= 15;
    if (g.plague) {
        g.people /= 2;
    }

    return g.people > 0;
}

void printResult(const Game& g) {
    double p = g.sumPercent / 10;
    double l = double(g.land) / g.people;
    cout << "\nИтоги десяти лет правления:\n";
    cout << "Средний процент умерших от голода: " << p << "%\n";
    cout << "Акров на одного жителя: " << l << '\n';
    if (p > 33 && l < 7) {
        cout << "Плохо. Народ изгнал вас из города.\n";
    } else if (p > 10 && l < 9) {
        cout << "Удовлетворительно. Народ больше не хочет видеть вас правителем.\n";
    } else if (p > 3 && l < 10) {
        cout << "Хорошо. Вы справились вполне неплохо.\n";
    } else {
        cout << "Отлично! Вы прекрасно управляли городом.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    Game g;
    cout << "Хаммурапи - Правитель Египта\n";
    if (loadGame(g)) {
        int choice = readInt("1 - продолжить игру, 2 - начать заново: ", 1, 2);
        if (choice == 2) {
            g = Game{};
            remove("save.txt");
        }
    } else {
        g = Game{};
    }

    if (g.price == 0) {
        g.price = randomInt(17, 26);
    }

    while (g.year <= 10) {
        cout << "\nМой повелитель, соизволь поведать тебе.\n";
        cout << "Год правления: " << g.year << '\n';
        showCity(g);
        cout << "Цена одного акра: " << g.price << '\n';

        int choice = readInt("1 - играть, 0 - сохранить и выйти: ", 0, 1);
        if (choice == 0) {
            if (saveGame(g)) {
                cout << "Игра сохранена.\n";
                return 0;
            }
            cout << "Не удалось сохранить игру.\n";
            continue;
        }

        if (!playYear(g)) {
            cout << "\nВы проиграли.\n";
            showCity(g);
            remove("save.txt");
            return 0;
        }
        g.year++;
        if (g.year <= 10) {
            g.price = randomInt(17, 26);
        }
    }

    cout << '\n';
    showCity(g);
    printResult(g);
    remove("save.txt");
    return 0;
}
