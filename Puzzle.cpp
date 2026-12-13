#include "Puzzle.h"
#include <algorithm>
#include <boost/random/uniform_int_distribution.hpp>
#include <climits>
#include <ctime>
#include <random>
#include <stdexcept>

namespace {
std::mt19937 generator(static_cast<unsigned>(std::time(nullptr)));

int area(int rows, int cols) {
    if (rows <= 0 || cols <= 0 || rows > INT_MAX / cols) {
        throw std::invalid_argument("Некорректный размер пазла");
    }
    return rows * cols;
}

Edge randomEdge() {
    boost::random::uniform_int_distribution<int> length(1, 5);
    boost::random::uniform_int_distribution<int> number(1, 100);
    boost::random::uniform_int_distribution<int> flag(0, 1);
    std::vector<int> values(length(generator));
    for (int& value : values) {
        value = number(generator);
    }
    return Edge(values, flag(generator) == 1);
}
}

Puzzle::Puzzle(int height, int width) {
    generate(height, width);
}

Puzzle::Puzzle(int height, int width, const std::vector<Tile>& pieces) {
    if (pieces.size() != static_cast<std::size_t>(area(height, width))) {
        throw std::invalid_argument("Неверное количество тайлов");
    }
    rows = height;
    cols = width;
    for (const Tile& piece : pieces) {
        tiles.emplace_back(piece);
    }
}

Puzzle::Puzzle(const Puzzle& other)
    : rows(other.rows), cols(other.cols), tiles(other.tiles),
      solved(other.solved) {
    updateLinks();
}

Puzzle& Puzzle::operator=(const Puzzle& other) {
    if (this != &other) {
        Puzzle copy(other);
        tiles.swap(copy.tiles);
        rows = copy.rows;
        cols = copy.cols;
        solved = copy.solved;
    }
    return *this;
}

void Puzzle::generate(int height, int width) {
    std::vector<PuzzleTile> result(area(height, width));
    for (int i = 0; i < height * width; ++i) {
        int row = i / width;
        int col = i % width;
        // Верхняя и левая грани уже заполнены предыдущими тайлами.
        if (col + 1 < width) {
            result[i][RIGHT] = randomEdge();
            result[i + 1][LEFT] = result[i][RIGHT].opposite();
        }
        if (row + 1 < height) {
            result[i][BOTTOM] = randomEdge();
            result[i + width][TOP] = result[i][BOTTOM].opposite();
        }
    }
    rows = height;
    cols = width;
    tiles.swap(result);
    shuffle();
}

void Puzzle::shuffle() {
    solved = false;
    updateLinks();
    std::shuffle(tiles.begin(), tiles.end(), generator);
}

bool Puzzle::canPlace(int position, const Tile& tile) const {
    int row = position / cols;
    int col = position % cols;
    if (tile[TOP].isFlat() != (row == 0) ||
        tile[LEFT].isFlat() != (col == 0) ||
        tile[BOTTOM].isFlat() != (row == rows - 1) ||
        tile[RIGHT].isFlat() != (col == cols - 1)) {
        return false;
    }
    return (row == 0 || tile[TOP].matches(tiles[position - cols][BOTTOM])) &&
           (col == 0 || tile[LEFT].matches(tiles[position - 1][RIGHT]));
}

bool Puzzle::solve(int position) {
    if (position == rows * cols) {
        return true;
    }
    // До position стоят выбранные тайлы, дальше перебираем оставшиеся.
    for (int i = position; i < rows * cols; ++i) {
        if (canPlace(position, tiles[i])) {
            std::swap(tiles[position], tiles[i]);
            if (solve(position + 1)) {
                return true;
            }
            std::swap(tiles[position], tiles[i]);
        }
    }
    return false;
}

bool Puzzle::solve() {
    if (!solved && !tiles.empty()) {
        solved = solve(0);
        updateLinks();
    }
    return solved;
}

void Puzzle::updateLinks() {
    for (int i = 0; i < rows * cols; ++i) {
        int row = i / cols;
        int col = i % cols;
        tiles[i].setNeighbour(TOP,
            solved && row > 0 ? &tiles[i - cols] : nullptr);
        tiles[i].setNeighbour(LEFT,
            solved && col > 0 ? &tiles[i - 1] : nullptr);
        tiles[i].setNeighbour(BOTTOM,
            solved && row + 1 < rows ? &tiles[i + cols] : nullptr);
        tiles[i].setNeighbour(RIGHT,
            solved && col + 1 < cols ? &tiles[i + 1] : nullptr);
    }
}

int Puzzle::getRows() const {
    return rows;
}

int Puzzle::getCols() const {
    return cols;
}

const PuzzleTile& Puzzle::getTile(int index) const {
    return tiles.at(index);
}

const PuzzleTile& Puzzle::getTile(int row, int col) const {
    if (row < 0 || col < 0 || row >= rows || col >= cols) {
        throw std::out_of_range("Тайл за пределами пазла");
    }
    return getTile(row * cols + col);
}

const PuzzleTile* Puzzle::getHead() const {
    return solved ? &tiles.front() : nullptr;
}
