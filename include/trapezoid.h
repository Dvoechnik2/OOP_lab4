#pragma once
#include "figure.h"
#include <memory>

template <Scalar T>
class Trapezoid : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1_, p2_, p3_, p4_;

public:
    Trapezoid()
            : p1_(std::make_unique<Point<T>>()),
              p2_(std::make_unique<Point<T>>()),
              p3_(std::make_unique<Point<T>>()),
              p4_(std::make_unique<Point<T>>()) {}

    Trapezoid(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4)
            : p1_(std::make_unique<Point<T>>(p1)),
              p2_(std::make_unique<Point<T>>(p2)),
              p3_(std::make_unique<Point<T>>(p3)),
              p4_(std::make_unique<Point<T>>(p4)) {}

    Point<T> geometricCenter() const override {
        Point<T> c1 = {(p1_->x + p2_->x + p3_->x) / 3.0, (p1_->y + p2_->y + p3_->y) / 3.0};
        Point<T> c2 = {(p1_->x + p3_->x + p4_->x) / 3.0, (p1_->y + p3_->y + p4_->y) / 3.0};
        double a1 = triangleArea(*p1_, *p2_, *p3_);
        double a2 = triangleArea(*p1_, *p3_, *p4_);
        if (std::abs(a1 + a2) < 1e-9) return {0,0};
        return {
                (c1.x * a1 + c2.x * a2) / (a1 + a2),
                (c1.y * a1 + c2.y * a2) / (a1 + a2)
        };
    }

    double area() const override {
        return triangleArea(*p1_, *p2_, *p3_) + triangleArea(*p1_, *p3_, *p4_);
    }

    void printVertices(std::ostream& os) const override {
        os << "Trapezoid: " << *p1_ << " " << *p2_ << " " << *p3_ << " " << *p4_;
    }

    void readData(std::istream& is) override {
        is >> *p1_ >> *p2_ >> *p3_ >> *p4_;
    }

    bool equals(const Figure<T>& other) const override {
        const Trapezoid<T>* other_trap = dynamic_cast<const Trapezoid<T>*>(&other);
        if (!other_trap) return false;
        Point<T> center1 = this->geometricCenter();
        Point<T> center2 = other_trap->geometricCenter();
        return center1 == center2;
    }
};
//
// Created by dvoechnik on 07.11.2025.
//
