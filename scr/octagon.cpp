#include "../include/octagon.h"
#include <algorithm>

Octagon::Octagon() {
    for (int i = 0; i < 8; ++i) {
        vertices[i] = Point{0, 0};
    }
}

Octagon::Octagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4,
                 const Point& p5, const Point& p6, const Point& p7, const Point& p8) {
    vertices[0] = p1;
    vertices[1] = p2;
    vertices[2] = p3;
    vertices[3] = p4;
    vertices[4] = p5;
    vertices[5] = p6;
    vertices[6] = p7;
    vertices[7] = p8;
}

Octagon::Octagon(const Octagon& other) {
    for (int i = 0; i < 8; ++i) {
        vertices[i] = other.vertices[i];
    }
}

Octagon::Octagon(Octagon&& other) noexcept {
    for (int i = 0; i < 8; ++i) {
        vertices[i] = std::move(other.vertices[i]);
    }
}

Octagon& Octagon::operator=(const Octagon& other) {
    if (this != &other) {
        for (int i = 0; i < 8; ++i) {
            vertices[i] = other.vertices[i];
        }
    }
    return *this;
}

Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this != &other) {
        for (int i = 0; i < 8; ++i) {
            vertices[i] = std::move(other.vertices[i]);
        }
    }
    return *this;
}

Point Octagon::geometricCenter() const {
    double cx = 0, cy = 0;
    for (int i = 0; i < 8; ++i) {
        cx += vertices[i].x;
        cy += vertices[i].y;
    }
    return Point{cx / 8, cy / 8};
}

Octagon::operator double() const {
    return area();
}

double Octagon::area() const {
    double area = 0.0;
    for (int i = 0; i < 8; ++i) {
        int next = (i + 1) % 8;
        area += vertices[i].x * vertices[next].y - 
                vertices[next].x * vertices[i].y;
    }
    return std::abs(area) / 2.0;
}

void Octagon::print(std::ostream& os) const {
    for (int i = 0; i < 8; ++i) {
        os << "(" << vertices[i].x << ", " << vertices[i].y << ")";
        if (i < 7) os << " ";
    }
}

void Octagon::read(std::istream& is) {
    for (int i = 0; i < 8; ++i) {
        is >> vertices[i].x >> vertices[i].y;
    }
}

bool Octagon::operator==(const Figure& other) const {
    if (const Octagon* octagon = dynamic_cast<const Octagon*>(&other)) {
        return *this == *octagon;
    }
    return false;
}

bool Octagon::operator==(const Octagon& other) const {
    Point sorted1[8];
    Point sorted2[8];
    std::copy(vertices, vertices + 8, sorted1);
    std::copy(other.vertices, other.vertices + 8, sorted2);

    auto cmp = [](const Point& a, const Point& b) {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    };

    std::sort(sorted1, sorted1 + 8, cmp);
    std::sort(sorted2, sorted2 + 8, cmp);

    for (int i = 0; i < 8; ++i) {
        if (std::abs(sorted1[i].x - sorted2[i].x) > 1e-9 ||
            std::abs(sorted1[i].y - sorted2[i].y) > 1e-9) {
            return false;
        }
    }
    return true;
}

std::unique_ptr<Figure> Octagon::clone() const {
    return std::unique_ptr<Figure>(new Octagon(*this));
}