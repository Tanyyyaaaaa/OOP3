#include "../include/triangle.h"
#include <algorithm>
#include <cmath>

Triangle::Triangle() : points_(nullptr), size_(0) {
    size_ = 3;
    points_ = new Point[size_];
}

Triangle::Triangle(const Point& point1, const Point& point2, const Point& point3) 
    : points_(nullptr), size_(0) {
    size_ = 3;
    points_ = new Point[size_]{point1, point2, point3};
}

Triangle::Triangle(const Triangle& other) : points_(nullptr), size_(0) {
    size_ = other.size_;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
}

Triangle::~Triangle() {
    if (points_) {
        delete[] points_;
    }
}

Point Triangle::geometricCenter() const {
    double cx = 0, cy = 0;
    for (size_t i = 0; i < size_; ++i) {
        cx += points_[i].x;
        cy += points_[i].y;
    }
    cx /= size_;
    cy /= size_;
    return Point{cx, cy};
}

Triangle::operator double() const {
    return area();
}

double Triangle::area() const {
    // Формула площади треугольника через координаты вершин
    double area = 0.5 * std::abs(
        (points_[1].x - points_[0].x) * (points_[2].y - points_[0].y) -
        (points_[2].x - points_[0].x) * (points_[1].y - points_[0].y)
    );
    return area;
}

void Triangle::print(std::ostream& os) const {
    for (size_t i = 0; i < size_; ++i) {
        os << "(" << points_[i].x << ", " << points_[i].y << ")";
        if (i < size_ - 1) os << " ";
    }
}

void Triangle::read(std::istream& is) {
    if (points_)
        delete[] points_;
    size_ = 3;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        is >> points_[i].x >> points_[i].y;
}

Triangle& Triangle::operator=(const Triangle& other) {
    if (this == &other) return *this;
    if (points_) delete[] points_;
    size_ = other.size_;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
    return *this;
}

Triangle& Triangle::operator=(Triangle&& other) noexcept {
    if (this == &other) return *this;
    if (points_) delete[] points_;
    points_ = other.points_;
    size_ = other.size_;
    other.points_ = nullptr;
    other.size_ = 0;
    return *this;
}

bool Triangle::operator==(const Figure& other) const {
    if (const Triangle* triangle = dynamic_cast<const Triangle*>(&other))
        return *this == *triangle;
    return false;
}

bool Triangle::operator==(const Triangle& other) const {
    if (size_ != other.size_) return false;
    
    Point sorted1[3], sorted2[3];
    std::copy(points_, points_ + size_, sorted1);
    std::copy(other.points_, other.points_ + other.size_, sorted2);
    
    auto cmp = [](const Point& a, const Point& b) {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    };
    
    std::sort(sorted1, sorted1 + size_, cmp);
    std::sort(sorted2, sorted2 + size_, cmp);
    
    for (size_t i = 0; i < size_; ++i) {
        if (std::abs(sorted1[i].x - sorted2[i].x) > 1e-9 ||
            std::abs(sorted1[i].y - sorted2[i].y) > 1e-9) {
            return false;
        }
    }
    return true;
}

std::unique_ptr<Figure> Triangle::clone() const {
    return std::unique_ptr<Figure>(new Triangle(*this));
}