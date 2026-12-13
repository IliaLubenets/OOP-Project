#pragma once
#include "Edge.h"
#include <array>

enum Direction { TOP, RIGHT, BOTTOM, LEFT };

class Tile {
    std::array<Edge, 4> edges;

public:
    Tile() = default;
    Tile(const Edge& top, const Edge& right,
         const Edge& bottom, const Edge& left);
    virtual ~Tile() = default;

    Edge& operator[](Direction side);
    const Edge& operator[](Direction side) const;
};
