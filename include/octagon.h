#pragma once
#include <cmath>
#include <iostream>
#include <memory>
#include "figure.h"

class Octagon : public Figure {
private:
    Point vertices[8];

public:
    Octagon();
    Octagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4,
            const Point& p5, const Point& p6, const Point& p7, const Point& p8);
    
    Octagon(const Octagon& other);
    Octagon(Octagon&& other) noexcept;
    
    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;

    Point geometricCenter() const override;
    operator double() const override;
    double area() const override;
    bool operator==(const Figure& other) const override;
    
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;

    bool operator==(const Octagon& other) const;

    std::unique_ptr<Figure> clone() const override;
};