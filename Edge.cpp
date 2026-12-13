#include "Edge.h"

Edge::Edge(const std::vector<int>& values, bool isConvex)
    : numbers(values), convex(!values.empty() && isConvex) {}

const std::vector<int>& Edge::getNumbers() const {
    return numbers;
}

bool Edge::isConvex() const {
    return convex;
}

bool Edge::isFlat() const {
    return numbers.empty();
}

Edge Edge::opposite() const {
    return Edge(numbers, !convex);
}

bool Edge::matches(const Edge& other) const {
    return !isFlat() && convex != other.convex && numbers == other.numbers;
}

bool Edge::operator==(const Edge& other) const {
    return convex == other.convex && numbers == other.numbers;
}

bool Edge::operator!=(const Edge& other) const {
    return !(*this == other);
}
