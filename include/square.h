#pragma once
#include "figure.h"
#include <memory>

template <Scalar T>
class Square : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1_, p2_, p3_, p4_;

public:
    Square()
            : p1_(std::make_unique<Point<T>>()),
              p2_(std::make_unique<Point<T>>()),
              p3_(std::make_unique<Point<T>>()),
              p4_(std::make_unique<Point<T>>()) {}

    Square(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4)
            : p1_(std::make_unique<Point<T>>(p1)),
              p2_(std::make_unique<Point<T>>(p2)),
              p3_(std::make_unique<Point<T>>(p3)),
              p4_(std::make_unique<Point<T>>(p4)) {}

    Point<T> geometricCenter() const override {
        return {
                (p1_->x + p2_->x + p3_->x + p4_->x) / 4,
                (p1_->y + p2_->y + p3_->y + p4_->y) / 4
        };
    }

    double area() const override {
        // Площадь по 2 треугольникам
        return triangleArea(*p1_, *p2_, *p3_) + triangleArea(*p1_, *p3_, *p4_);
    }

    void printVertices(std::ostream& os) const override {
        os << "Square: " << *p1_ << " " << *p2_ << " " << *p3_ << " " << *p4_;
    }

    void readData(std::istream& is) override {
        is >> *p1_ >> *p2_ >> *p3_ >> *p4_;
    }

    bool equals(const Figure<T>& other) const override {
        const Square<T>* other_sq = dynamic_cast<const Square<T>*>(&other);
        if (!other_sq) return false;
        Point<T> center1 = this->geometricCenter();
        Point<T> center2 = other_sq->geometricCenter();
        return center1 == center2;
    }
};
//
// Created by dvoechnik on 07.11.2025.
//