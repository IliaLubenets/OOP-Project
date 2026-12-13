#pragma once
#include <vector>

class Edge {
    std::vector<int> numbers;
    bool convex = false;

public:
    Edge() = default;
    Edge(const std::vector<int>& values, bool isConvex);
    ~Edge() = default;

    const std::vector<int>& getNumbers() const;
    bool isConvex() const;
    bool isFlat() const;
    Edge opposite() const;
    bool matches(const Edge& other) const;
    bool operator==(const Edge& other) const;
    bool operator!=(const Edge& other) const;
};
