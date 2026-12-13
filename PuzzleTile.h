#pragma once
#include "Tile.h"

class PuzzleTile final : public Tile {
    // Памятью владеет вектор пазла. Указатели только связывают соседей.
    std::array<const PuzzleTile*, 4> neighbours{};

public:
    PuzzleTile() = default;
    explicit PuzzleTile(const Tile& tile);
    ~PuzzleTile() override = default;

    void setNeighbour(Direction side, const PuzzleTile* tile);
    const PuzzleTile* getNeighbour(Direction side) const;
};
