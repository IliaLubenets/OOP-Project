#include "PuzzleTile.h"

PuzzleTile::PuzzleTile(const Tile& tile) : Tile(tile) {}

void PuzzleTile::setNeighbour(Direction side, const PuzzleTile* tile) {
    neighbours.at(side) = tile;
}

const PuzzleTile* PuzzleTile::getNeighbour(Direction side) const {
    return neighbours.at(side);
}
