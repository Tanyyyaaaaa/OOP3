#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <memory>
#include <utility>
#include "point.h"

class Figure {
public:
    virtual ~Figure() = default;
    virtual Point geometricCenter() const = 0;
    virtual operator double() const = 0;
    virtual double area() const = 0;
    virtual bool operator==(const Figure& other) const = 0;
    virtual std::unique_ptr<Figure> clone() const = 0;

    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;

    friend std::ostream& operator<<(std::ostream& os, const Figure& figure);
    friend std::istream& operator>>(std::istream& is, Figure& figure);
};

#endif