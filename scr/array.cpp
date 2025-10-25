#include "../include/array.h"
#include <algorithm>

FigureArray::FigureArray() 
    : data(nullptr), capacity(0), size_(0), total_area_val(0.0) {}

FigureArray::FigureArray(size_t initial_capacity) 
    : data(new Figure*[initial_capacity]), capacity(initial_capacity), size_(0), total_area_val(0.0) {
    for (size_t i = 0; i < capacity; ++i) {
        data[i] = nullptr;
    }
}

FigureArray::FigureArray(const FigureArray& other) 
    : data(new Figure*[other.capacity]), capacity(other.capacity), 
      size_(other.size_), total_area_val(other.total_area_val) {
    for (size_t i = 0; i < size_; ++i) {
        data[i] = other.data[i] ? other.data[i]->clone().release() : nullptr;
    }
    for (size_t i = size_; i < capacity; ++i) {
        data[i] = nullptr;
    }
}

FigureArray::FigureArray(FigureArray&& other) noexcept 
    : data(other.data), capacity(other.capacity), 
      size_(other.size_), total_area_val(other.total_area_val) {
    other.data = nullptr;
    other.capacity = 0;
    other.size_ = 0;
    other.total_area_val = 0.0;
}

FigureArray::~FigureArray() {
    for (size_t i = 0; i < size_; ++i) {
        delete data[i];
    }
    delete[] data;
}

// присваивание с проверкой
FigureArray& FigureArray::operator=(const FigureArray& other) {
    if (this != &other) {
        Figure** new_data = new Figure*[other.capacity];
        
        for (size_t i = 0; i < other.size_; ++i) {
            new_data[i] = other.data[i];
        }
        for (size_t i = other.size_; i < other.capacity; ++i) {
            new_data[i] = nullptr;
        }
        
        for (size_t i = 0; i < size_; ++i) {
            delete data[i];
        }
        delete[] data;
        
        data = new_data;
        capacity = other.capacity;
        size_ = other.size_;
        total_area_val = other.total_area_val;
    }
    return *this;
}

// перемещение присваивание
FigureArray& FigureArray::operator=(FigureArray&& other) noexcept {
    if (this != &other) {
        for (size_t i = 0; i < size_; ++i) {
            delete data[i];
        }
        delete[] data;
        
        data = other.data;
        capacity = other.capacity;
        size_ = other.size_;
        total_area_val = other.total_area_val;
        
        other.data = nullptr;
        other.capacity = 0;
        other.size_ = 0;
        other.total_area_val = 0.0;
    }
    return *this;
}

void FigureArray::resize(size_t new_capacity) {
    Figure** new_data = new Figure*[new_capacity];
    
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data[i];
    }
    
    for (size_t i = size_; i < new_capacity; ++i) {
        new_data[i] = nullptr;
    }
    
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

void FigureArray::updateTotalArea() {
    total_area_val = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        if (data[i] != nullptr) {
            total_area_val += static_cast<double>(*data[i]);
        }
    }
}

void FigureArray::validateIndex(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
}

void FigureArray::add(Figure* figure) {
    if (size_ >= capacity) {
        resize(capacity == 0 ? 2 : capacity * 2);
    }
    data[size_] = figure;
    ++size_;
    if (figure != nullptr) {
        total_area_val += static_cast<double>(*figure);
    }
}

void FigureArray::remove(size_t index) {
    validateIndex(index);
    
    if (data[index] != nullptr) {
        total_area_val -= static_cast<double>(*data[index]);
        delete data[index];
        data[index] = nullptr;
    }
    
    for (size_t i = index; i < size_ - 1; ++i) {
        data[i] = data[i + 1];
    }
    data[size_ - 1] = nullptr;
    --size_;
}

void FigureArray::clear() {
    for (size_t i = 0; i < size_; ++i) {
        if (data[i] != nullptr) {
            delete data[i];
        }
    }
    size_ = 0;
    total_area_val = 0.0;
}

// доступ
Figure*& FigureArray::operator[](size_t index) {
    validateIndex(index);
    return data[index];
}

const Figure* FigureArray::operator[](size_t index) const {
    validateIndex(index);
    return data[index];
}

// получение инф
size_t FigureArray::size() const {
    return size_;
}

double FigureArray::totalArea() const {
    return total_area_val;
}

size_t FigureArray::get_capacity() const {
    return capacity;
}

bool FigureArray::is_empty() const {
    return size_ == 0;
}