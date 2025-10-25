#include "../include/square.h"
#include <algorithm>
#include <cmath>

// Приватные поля, которые нужно добавить в класс
// private:
//     Point* points_;
//     size_t size_;

Square::Square() {
    size_ = 4;
    points_ = new Point[size_];
}

Square::Square(const Point& point1, const Point& point2, const Point& point3, const Point& point4) {
    size_ = 4;
    points_ = new Point[size_]{point1, point2, point3, point4};
}

Square::Square(const Square& other) {
    size_ = other.size_;
    points_ = new Point[size_];

    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
}

// Геометрический центр
Point Square::geometricCenter() const {
    double cx = 0, cy = 0;

    for (size_t i = 0; i < size_; ++i) {
        cx += points_[i].x;
        cy += points_[i].y;
    }

    cx /= size_;
    cy /= size_;

    return Point{cx, cy};
}

// Площадь
double Square::area() const {
    double dx = points_[1].x - points_[0].x;
    double dy = points_[1].y - points_[0].y;

    double side = std::sqrt(dx * dx + dy * dy);
    return side * side;
}

// Оператор преобразования в double (нужно добавить в класс)
Square::operator double() const {
    return area();
}

void Square::print(std::ostream& os) const {
    for (size_t i = 0; i < size_; ++i)
        os << "(" << points_[i].x << ", " << points_[i].y << ") ";
}

void Square::read(std::istream& is) {
    if (points_)
        delete[] points_;

    size_ = 4;
    points_ = new Point[size_];

    for (size_t i = 0; i < size_; ++i)
        is >> points_[i].x >> points_[i].y;
}

// Оператор присваивания
Square& Square::operator=(const Square& other) {
    if (this == &other)
        return *this;

    if (points_)
        delete[] points_;
        
    size_ = other.size_;
    points_ = new Point[size_];
    
    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
        
    return *this;
}

// Перемещающее присваивание
Square& Square::operator=(Square&& other) noexcept {
    if (this == &other)
        return *this;

    if (points_)
        delete[] points_;
        
    points_ = other.points_;
    size_ = other.size_;
    
    other.points_ = nullptr;
    other.size_ = 0;
    
    return *this;
}

// Сравнение с Figure
bool Square::operator==(const Figure& other) const {
    if (const Square* square = dynamic_cast<const Square*>(&other))
        return *this == *square;
    return false;
}

// Сравнение с Square
bool Square::operator==(const Square& other) const {
    if (size_ != other.size_)
        return false;

    Point sorted1[4];
    Point sorted2[4];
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

std::unique_ptr<Figure> Square::clone() const {
    return std::unique_ptr<Figure>(new Square(*this));
}

Square::~Square() {
    if (points_) {
        delete[] points_;
    }
}