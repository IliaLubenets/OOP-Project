#include "Puzzle.h"
#include <iostream>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif

void print(const Edge& edge) {
    if (edge.isFlat()) {
        std::cout << "0";
        return;
    }
    std::cout << (edge.isConvex() ? "+[" : "-[");
    const auto& numbers = edge.getNumbers();
    for (std::size_t i = 0; i < numbers.size(); ++i) {
        if (i > 0) {
            std::cout << ',';
        }
        std::cout << numbers[i];
    }
    std::cout << ']';
}

void print(const Tile& tile) {
    for (Direction side : {TOP, RIGHT, BOTTOM, LEFT}) {
        print(tile[side]);
        std::cout << ' ';
    }
    std::cout << '\n';
}

void show(const Puzzle& puzzle) {
    std::cout << "Грани по часовой стрелке от верхней. "
                 "+ выпуклая, - вогнутая, 0 плоская.\n";
    if (!puzzle.getHead()) {
        for (int i = 0; i < puzzle.getRows() * puzzle.getCols(); ++i) {
            std::cout << i + 1 << ") ";
            print(puzzle.getTile(i));
        }
        return;
    }
    int r = 1;
    for (auto row = puzzle.getHead(); row; row = row->getNeighbour(BOTTOM)) {
        int c = 1;
        for (auto tile = row; tile; tile = tile->getNeighbour(RIGHT)) {
            std::cout << '(' << r << ", " << c++ << ") ";
            print(*tile);
        }
        ++r;
    }
}

int readNumber(const char* prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return value;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Введите целое число.\n";
    }
}

int runConsole() {
    Puzzle puzzle;
    while (true) {
        int choice = readNumber("\n1. Создать пазл\n2. Показать тайлы\n"
                                "3. Перемешать\n4. Собрать и показать\n"
                                "0. Выход\n> ");
        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            int rows = readNumber("Строки: ");
            int cols = readNumber("Столбцы: ");
            if (rows < 1 || cols < 1 || rows > 100 / cols) {
                std::cout << "Допустимо от 1 до 100 тайлов.\n";
                continue;
            }
            puzzle.generate(rows, cols);
            std::cout << "Пазл создан и перемешан.\n";
        } else if (puzzle.getRows() == 0) {
            std::cout << "Сначала создайте пазл.\n";
        } else if (choice == 2) {
            show(puzzle);
        } else if (choice == 3) {
            puzzle.shuffle();
            std::cout << "Тайлы перемешаны.\n";
        } else if (choice == 4) {
            if (puzzle.solve()) {
                std::cout << "Пазл собран.\n";
                show(puzzle);
            } else {
                std::cout << "Решения нет.\n";
            }
        } else {
            std::cout << "Нет такого пункта.\n";
        }
    }
}

#ifdef TEST_PUZZLE
void runTests();
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
#ifdef TEST_PUZZLE
    runTests();
    return 0;
#else
    return runConsole();
#endif
}
