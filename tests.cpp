#include "Puzzle.h"
// Проверки должны работать и при сборке Release.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <climits>
#include <stdexcept>

int runConsole();

template <typename Exception, typename Action>
void assertThrows(Action action) {
    try {
        action();
    } catch (const Exception&) {
        return;
    }
    assert(false && "Expected exception was not thrown");
}

void testEdgesAndTiles() {
    Edge flat;
    Edge a({1, 2}, true);
    Edge b({1, 2}, false);
    assert(flat.isFlat());
    assert(flat == Edge({}, true));
    assert(!flat.matches(flat));
    assert(a.isConvex() && !b.isConvex());
    assert(a.getNumbers() == std::vector<int>({1, 2}));
    assert(a.matches(b) && b.matches(a));
    assert(a != b && a.opposite() == b);
    assert(!a.matches(a));
    assert(!a.matches(Edge({2, 1}, false)));
    assert(!a.matches(Edge({1}, false)));

    Tile tile(flat, a, b, flat);
    tile[LEFT] = a;
    const Tile& view = tile;
    assert(view[TOP].isFlat() && view[RIGHT] == a);
    assert(view[BOTTOM] == b && view[LEFT] == a);
    PuzzleTile first(tile);
    PuzzleTile second;
    assert(first[RIGHT] == a && !first.getNeighbour(RIGHT));
    first.setNeighbour(RIGHT, &second);
    assert(first.getNeighbour(RIGHT) == &second);
}

void checkSolution(const Puzzle& puzzle) {
    assert(puzzle.getHead() == &puzzle.getTile(0));
    const int dr[] = {-1, 0, 1, 0};
    const int dc[] = {0, 1, 0, -1};
    for (int r = 0; r < puzzle.getRows(); ++r) {
        for (int c = 0; c < puzzle.getCols(); ++c) {
            const auto& tile = puzzle.getTile(r, c);
            for (Direction side : {TOP, RIGHT, BOTTOM, LEFT}) {
                int y = r + dr[side];
                int x = c + dc[side];
                if (y < 0 || x < 0 || y >= puzzle.getRows() ||
                    x >= puzzle.getCols()) {
                    assert(!tile.getNeighbour(side));
                    assert(tile[side].isFlat());
                } else {
                    const auto& next = puzzle.getTile(y, x);
                    auto opposite = static_cast<Direction>((side + 2) % 4);
                    assert(tile.getNeighbour(side) == &next);
                    assert(tile[side].matches(next[opposite]));
                }
            }
        }
    }
}

void testSize(int rows, int cols) {
    Puzzle puzzle(rows, cols);
    assert(puzzle.getRows() == rows && puzzle.getCols() == cols);
    assert(!puzzle.getHead());
    assert(puzzle.solve());
    checkSolution(puzzle);
    Puzzle copy(puzzle);
    Puzzle assigned;
    assigned = puzzle;
    puzzle.shuffle();
    assert(!puzzle.getHead());
    for (int i = 0; i < rows * cols; ++i) {
        for (Direction side : {TOP, RIGHT, BOTTOM, LEFT}) {
            assert(!puzzle.getTile(i).getNeighbour(side));
        }
    }
    checkSolution(copy);
    checkSolution(assigned);
    assert(puzzle.solve());
    assert(puzzle.solve());
    checkSolution(puzzle);
    puzzle.generate(1, 1);
    assert(!puzzle.getHead() && puzzle.solve());
    checkSolution(puzzle);
}

void testSearch() {
    Edge flat;
    Edge a({1}, true);
    Edge b({2}, true);
    Tile start(flat, a, flat, flat);
    Tile end(flat, flat, flat, b.opposite());
    Tile wrongFirst(flat, b, flat, a.opposite());
    Tile loop(flat, a, flat, a.opposite());
    // Первый подходящий кандидат ведёт в тупик. Нужен возврат.
    Puzzle line(1, 4, {start, wrongFirst, loop, end});
    assert(line.solve());
    checkSolution(line);
    assert(line.getTile(1)[RIGHT] == a);
    Puzzle impossible(1, 2, {start, end});
    assert(!impossible.solve() && !impossible.getHead());
}

void testConsole() {
    std::istringstream input(
        "abc\n2\n1\n11\n10\n1\n2\n2\n2\n3\n4\n9\n0\n");
    std::ostringstream output;
    auto* oldInput = std::cin.rdbuf(input.rdbuf());
    auto* oldOutput = std::cout.rdbuf(output.rdbuf());
    int result = runConsole();
    std::cin.rdbuf(oldInput);
    std::cout.rdbuf(oldOutput);

    assert(result == 0);
    const std::string log = output.str();
    std::size_t pos = 0;
    for (const std::string message : {
             "Введите целое число.", "Сначала создайте пазл.",
             "Допустимо от 1 до 100 тайлов.", "Пазл создан и перемешан.",
             "1) ", "4) ", "Тайлы перемешаны.", "Пазл собран.",
             "(1, 1) 0 ", "(1, 2) ", "(2, 1) ", "(2, 2) ",
             "Нет такого пункта."}) {
        pos = log.find(message, pos);
        assert(pos != std::string::npos);
        pos += message.size();
    }
}

void runTests() {
    testConsole();
    testEdgesAndTiles();
    testSearch();
    testSize(1, 1);
    testSize(1, 5);
    testSize(5, 1);
    testSize(2, 2);
    testSize(3, 3);
    testSize(3, 4);
    Puzzle empty;
    assert(!empty.solve());
    assertThrows<std::invalid_argument>([&] { empty.generate(0, 2); });
    assertThrows<std::invalid_argument>([&] { empty.generate(2, -1); });
    assertThrows<std::invalid_argument>([&] { empty.generate(INT_MAX, 2); });
    assertThrows<std::invalid_argument>([&] { Puzzle(1, 2, {}); });
    assertThrows<std::out_of_range>([&] { empty.getTile(-1); });
    assertThrows<std::out_of_range>([&] { empty.getTile(0, 0); });
    std::cout << "Все тесты успешно пройдены.\n";
}
