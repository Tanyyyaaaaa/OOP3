#pragma once
#include <cmath>
#include <iostream>
#include <memory>
#include "figure.h"

class Triangle : public Figure {
private:
    Point* points_;
    size_t size_;

public:
    Triangle();
    Triangle(const Point& point1, const Point& point2, const Point& point3);
    Triangle(const Triangle& other);

    Point geometricCenter() const override;
    operator double() const override;
    double area() const override;

    void print(std::ostream& ostream) const override;
    void read(std::istream& istream) override;

    Triangle& operator=(const Triangle& other);
    Triangle& operator=(Triangle&& other) noexcept;

    bool operator==(const Figure& other) const override;
    bool operator==(const Triangle& other) const;
    std::unique_ptr<Figure> clone() const override;
};