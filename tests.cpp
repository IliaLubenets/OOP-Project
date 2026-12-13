#include "Puzzle.h"
#include <boost/core/lightweight_test.hpp>
#include <climits>
#include <stdexcept>

void testEdgesAndTiles() {
    Edge flat;
    Edge a({1, 2}, true);
    Edge b({1, 2}, false);
    BOOST_TEST(flat.isFlat());
    BOOST_TEST(flat == Edge({}, true));
    BOOST_TEST(!flat.matches(flat));
    BOOST_TEST(a.isConvex() && !b.isConvex());
    BOOST_TEST(a.getNumbers() == std::vector<int>({1, 2}));
    BOOST_TEST(a.matches(b) && b.matches(a));
    BOOST_TEST(a != b && a.opposite() == b);
    BOOST_TEST(!a.matches(a));
    BOOST_TEST(!a.matches(Edge({2, 1}, false)));
    BOOST_TEST(!a.matches(Edge({1}, false)));

    Tile tile(flat, a, b, flat);
    tile[LEFT] = a;
    const Tile& view = tile;
    BOOST_TEST(view[TOP].isFlat() && view[RIGHT] == a);
    BOOST_TEST(view[BOTTOM] == b && view[LEFT] == a);
    PuzzleTile first(tile);
    PuzzleTile second;
    BOOST_TEST(first[RIGHT] == a && !first.getNeighbour(RIGHT));
    first.setNeighbour(RIGHT, &second);
    BOOST_TEST(first.getNeighbour(RIGHT) == &second);
}

void checkSolution(const Puzzle& puzzle) {
    BOOST_TEST(puzzle.getHead() == &puzzle.getTile(0));
    const int dr[] = {-1, 0, 1, 0};
    const int dc[] = {0, 1, 0, -1};
    for (int r = 0; r < puzzle.getRows(); ++r) {
        for (int c = 0; c < puzzle.getCols(); ++c) {
            const auto& tile = puzzle.getTile(r, c);
            for (Direction side : {TOP, RIGHT, BOTTOM, LEFT}) {
                int y = r + dr[side];
                int x = c + dc[side];
                if (y < 0 || x < 0 || y >= puzzle.getRows() || x >= puzzle.getCols()) {
                    BOOST_TEST(!tile.getNeighbour(side));
                    BOOST_TEST(tile[side].isFlat());
                } else {
                    const auto& next = puzzle.getTile(y, x);
                    auto opposite = static_cast<Direction>((side + 2) % 4);
                    BOOST_TEST(tile.getNeighbour(side) == &next);
                    BOOST_TEST(tile[side].matches(next[opposite]));
                }
            }
        }
    }
}

void testSize(int rows, int cols) {
    Puzzle puzzle(rows, cols);
    BOOST_TEST(puzzle.getRows() == rows && puzzle.getCols() == cols);
    BOOST_TEST(!puzzle.getHead());
    BOOST_TEST(puzzle.solve());
    checkSolution(puzzle);
    Puzzle copy(puzzle);
    Puzzle assigned;
    assigned = puzzle;
    puzzle.shuffle();
    BOOST_TEST(!puzzle.getHead());
    for (int i = 0; i < rows * cols; ++i) {
        for (Direction side : {TOP, RIGHT, BOTTOM, LEFT}) {
            BOOST_TEST(!puzzle.getTile(i).getNeighbour(side));
        }
    }
    checkSolution(copy);
    checkSolution(assigned);
    BOOST_TEST(puzzle.solve());
    BOOST_TEST(puzzle.solve());
    checkSolution(puzzle);
    puzzle.generate(1, 1);
    BOOST_TEST(!puzzle.getHead() && puzzle.solve());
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
    BOOST_TEST(line.solve());
    checkSolution(line);
    BOOST_TEST(line.getTile(1)[RIGHT] == a);
    Puzzle impossible(1, 2, {start, end});
    BOOST_TEST(!impossible.solve() && !impossible.getHead());
}

int main() {
    testEdgesAndTiles();
    testSearch();
    testSize(1, 1);
    testSize(1, 5);
    testSize(5, 1);
    testSize(2, 2);
    testSize(3, 3);
    testSize(3, 4);
    Puzzle empty;
    BOOST_TEST(!empty.solve());
    BOOST_TEST_THROWS(empty.generate(0, 2), std::invalid_argument);
    BOOST_TEST_THROWS(empty.generate(2, -1), std::invalid_argument);
    BOOST_TEST_THROWS(empty.generate(INT_MAX, 2), std::invalid_argument);
    BOOST_TEST_THROWS(Puzzle(1, 2, {}), std::invalid_argument);
    BOOST_TEST_THROWS(empty.getTile(-1), std::out_of_range);
    BOOST_TEST_THROWS(empty.getTile(0, 0), std::out_of_range);
    return boost::report_errors();
}
