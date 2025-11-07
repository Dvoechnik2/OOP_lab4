#pragma once
#include "point.h"
#include <iostream>

template <Scalar T>
class Figure {
public:
    virtual ~Figure() = default;
    virtual Point<T> geometricCenter() const = 0;
    virtual void printVertices(std::ostream& os) const = 0;
    virtual void readData(std::istream& is) = 0;
    virtual double area() const = 0;
    virtual bool equals(const Figure<T>& other) const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Figure<T>& fig) {
        fig.printVertices(os);
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Figure<T>& fig) {
        fig.readData(is);
        return is;
    }

    explicit operator double() const {
        return area();
    }
};

template <Scalar T>
inline bool operator==(const Figure<T>& lhs, const Figure<T>& rhs) {
    return lhs.equals(rhs);
}