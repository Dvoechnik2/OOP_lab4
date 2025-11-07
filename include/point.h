#pragma once
#include <iostream>
#include <cmath>
#include <concepts>

template <class T>
concept Scalar = std::is_scalar_v<T>;

template <Scalar T>
struct Point {
    T x = 0.0, y = 0.0;
};

template <Scalar T>
std::istream& operator>>(std::istream& is, Point<T>& p) {
    is >> p.x >> p.y;
    return is;
}

template <Scalar T>
std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

template <Scalar T>
bool operator==(const Point<T>& lhs, const Point<T>& rhs) {
    const double EPS = 1e-9;
    return std::abs(static_cast<double>(lhs.x - rhs.x)) < EPS &&
           std::abs(static_cast<double>(lhs.y - rhs.y)) < EPS;
}

template <Scalar T>
double triangleArea(const Point<T>& a, const Point<T>& b, const Point<T>& c) {
    return 0.5 * std::abs(a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
}

