#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <vector>
#include <stdexcept>
#include <iostream>

template<typename T>
class Array {
private:
    std::shared_ptr<T[]> items;
    size_t cap;             
    size_t size_;                

    void resize(size_t newCap) {
        std::shared_ptr<T[]> itemNew = std::shared_ptr<T[]>(new T[newCap]);
        
        for (size_t i = 0; i < size_; ++i) {
            itemNew[i] = std::move(items[i]);
        }
        
        items = std::move(itemNew);
        cap = newCap;
    }

public:
    Array() : items(new T[10]), cap(10), size_(0) {} 
    

    Array(const Array& other) : items(new T[other.cap]), cap(other.cap), size_(other.size_) {
        for (size_t i = 0; i < size_; ++i) {
            items[i] = other.items[i];
        }
    }
    Array(Array&& other) noexcept 
        : items(std::move(other.items)), cap(other.cap), size_(other.size_) {
        other.cap = 0;
        other.size_ = 0;
    }
    
    ~Array() = default;
    
    Array& operator=(const Array& other) {
        if (this != &other) {

            std::shared_ptr<T[]> itemNew = std::shared_ptr<T[]>(new T[other.cap]);
            
            for (size_t i = 0; i < other.size_; ++i) {
                itemNew[i] = other.items[i];
            }
            
            items = std::move(itemNew);
            cap = other.cap;
            size_ = other.size_;
        }
        return *this;
    }
    
    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            items = std::move(other.items);
            cap = other.cap;
            size_ = other.size_;
            other.cap = 0;
            other.size_ = 0;
        }
        return *this;
    }

    void add(T fig) {
        if (size_ >= cap) {
            resize(cap * 2);
        }
        items[size_] = std::move(fig);
        ++size_;
    }
    
    void remove(int i) {
        if (i < 0 || i >= static_cast<int>(size_)) {
            throw std::out_of_range("Ууулетаю на Гаити");
        }
        for (size_t j = i; j < size_ - 1; ++j) {
            items[j] = std::move(items[j + 1]);
        }
        --size_;
    }
    

    void showAll() const {
        for (size_t i = 0; i < size_; ++i) {
            std::cout << "Элемент " << i + 1 << ":" << std::endl;
            std::cout << *items[i] << std::endl;
        }
    }
    
    double allSquare() const {
        double total = 0;
        for (size_t i = 0; i < size_; ++i) {
            total += static_cast<double>(*items[i]);
        }
        return total;
    }
    

    void showCenters() const {
        for (size_t i = 0; i < size_; ++i) {
            auto center = items[i]->getCenter();
            std::cout << "Центр элемента " << i + 1 << ": " << *center << std::endl;
        }
    }
    
    void showSquares() const {
        for (size_t i = 0; i < size_; ++i) {
            std::cout << "Площадь элемента " << i + 1 << ": " << items[i]->area() << std::endl;
        }
    }
    size_t count() const {
        return size_;
    }
    
    T get(size_t i) const {
        if (i >= size_) {
            throw std::out_of_range("Ууулетааю на Гаити");
        }
        return items[i];
    }
    
    T operator[](size_t i) const {
        return get(i);
    }
    
    void clear() {
        items = std::shared_ptr<T[]>(new T[10]);
        cap = 10;
        size_ = 0;
    }
    
    size_t getCapacity() const {
        return cap;
    }
};

#endif