#include <iostream>
#include <stdexcept>
#include <memory>
#include "figure.h"

class FigureArray {
private:
    Figure** data;
    size_t capacity;
    size_t size_;
    double total_area_val;

    void resize(size_t new_capacity);
    void updateTotalArea();
    void validateIndex(size_t index) const; 

public:
    FigureArray();
    FigureArray(size_t initial_сapacity);
    FigureArray(const FigureArray& other);
    FigureArray(FigureArray&& other) noexcept;
    ~FigureArray();

    FigureArray& operator=(const FigureArray& other);
    FigureArray& operator=(FigureArray&& other) noexcept;

    Figure*& operator[](size_t index);
    const Figure* operator[](size_t index) const;

    void add(Figure* figure);
    void remove(size_t index);
    void clear();

    size_t size() const;
    double totalArea() const;
    size_t get_capacity() const;
    bool is_empty() const;
};