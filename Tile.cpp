#include "Tile.h"

Tile::Tile(const Edge& top, const Edge& right,
           const Edge& bottom, const Edge& left)
    : edges{top, right, bottom, left} {}

Edge& Tile::operator[](Direction side) {
    return edges.at(side);
}

const Edge& Tile::operator[](Direction side) const {
    return edges.at(side);
}
