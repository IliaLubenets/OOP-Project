#pragma once
#include "PuzzleTile.h"

class Puzzle {
    int rows = 0;
    int cols = 0;
    std::vector<PuzzleTile> tiles;
    bool solved = false;

    bool canPlace(int position, const Tile& tile) const;
    bool solve(int position);
    void updateLinks();

public:
    Puzzle() = default;
    Puzzle(int height, int width);
    Puzzle(int height, int width, const std::vector<Tile>& pieces);
    Puzzle(const Puzzle& other);
    Puzzle& operator=(const Puzzle& other);
    ~Puzzle() = default;

    void generate(int height, int width);
    void shuffle();
    bool solve();
    int getRows() const;
    int getCols() const;
    const PuzzleTile& getTile(int index) const;
    const PuzzleTile& getTile(int row, int col) const;
    const PuzzleTile* getHead() const;
};
