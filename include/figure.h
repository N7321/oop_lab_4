#ifndef FIGURE_H
#define FIGURE_H

#include "point.h"
#include <concepts>
#include <iostream>
#include <memory>
#include <vector>
#include <cmath>
#include "concept.h"


template<Scalar T>
class Figure{
    protected:
    std::unique_ptr<Point<T>> center;
    T radius;
    public:
    Figure(T x, T y, T r) : center(std::make_unique<Point<T>>(x,y)), radius(r) {}
    Figure(const Figure& other){
        this->center = std::make_unique<Point<T>>(other.center->getx(), other.center->gety());
        this->radius = other.radius;
    }
    virtual ~Figure() = default;
    virtual std::unique_ptr<Point<T>> getCenter() const{
        return std::make_unique<Point<T>>(center->getx(), center->gety());
    }
    virtual double area() const = 0;
    virtual void printVertices(std::ostream& out) const = 0;
    virtual void readData(std::istream& input) = 0;
    virtual operator double() const {
        return area();
    }
    virtual bool operator==(const Figure<T>& other) const {
    return *center == *(other.center) && radius == other.radius;
}
    
    Figure& operator=(const Figure& other) {
        if (this != &other) {
            center = std::make_unique<Point<T>>(other.center->getx(), other.center->gety());
            radius = other.radius;
        }
        return *this;
    }
    Figure& operator=(Figure&& other) noexcept {
        if (this != &other) {
            center = std::move(other.center);
            radius = std::move(other.radius);
        }
        return *this;
    }
    friend std::ostream& operator<<(std::ostream& out, const Figure<T>& fig) {
        fig.printVertices(out);
        auto center = fig.getCenter();
        out << "Геометрический центр: " << *center << std::endl;
        out << "Площадь: " << fig.area() << std::endl;
        return out;
    }
    
    friend std::istream& operator>>(std::istream& input, Figure<T>& fig) {
        fig.readData(input);
        return input;
    }
};



template<Scalar T>
class Square: public Figure<T>{
    public:
    Square(T x, T y, T r): Figure<T>(x, y,r){}
    Square(const Square& other) : Figure<T>(other) {}
    double area() const override{
        return 2.0 * this->radius * this->radius;
    }
    void printVertices(std::ostream& out) const override{
        T x = this->center->getx();
        T y = this->center->gety();
        T r = this->radius;

        std::vector<Point<T>> v = {Point<T>(x,y-r), Point<T>(x+r,y), Point<T>(x,y+r), Point<T>(x-r,y)};
        for(int i = 0; i < 4; ++i){
            out << v[i] << " ";
        }
        out << std::endl;
    }
    void readData(std::istream& input) override {
        T x, y, radius;
        input >> x >> y >> radius;
        this->center = std::make_unique<Point<T>>(x, y);
        this->radius = radius;
    }

};


template<Scalar T>
class Rectangle: public Figure<T>{
    private:
    T ratio;
    public:
    Rectangle(T x, T y, T r, T ratio): Figure<T>(x,y,r), ratio(ratio) {}
    Rectangle(Rectangle& other): Figure<T>(other){
        this->ratio = other.ratio;
    }
    double area() const override{
        T height = (2.0 * this->radius) / std::sqrt(1 + ratio * ratio);
        T width = ratio * height;
        return height * width;
    }
    void printVertices(std::ostream& out) const override{
        T x = this->center->getx();
        T y = this->center->gety();
        T height = (2.0 * this->radius) / std::sqrt(1 + ratio * ratio);
        T width = ratio * height;
        std::vector<Point<T>> v = {Point<T>(x - width/2, y - height/2),  
            Point<T>(x + width/2, y - height/2),  
            Point<T>(x + width/2, y + height/2),  
            Point<T>(x - width/2, y + height/2)   
        };
        for(int i = 0; i < 4; ++i){
            out << v[i]<< " ";
        }
        out << std::endl;
    }
    void readData(std::istream& input) override {
        T x, y, radius, ratio;
        input >> x >> y >> radius >> ratio;
        this->center = std::make_unique<Point<T>>(x, y);
        this->radius = radius;
        this->ratio = ratio;
    }
    bool operator==(const Figure<T>& other) const override {
    if (typeid(*this) != typeid(other)) {
        return false;
    }
    const Rectangle& otherRect = static_cast<const Rectangle&>(other);
    return Figure<T>::operator==(other) && ratio == otherRect.ratio;
}
    
};


template<Scalar T>
class Trapezoid : public Figure<T>{
    private:
    T top;
    T bottom;
    T h;
    public:
    Trapezoid(T x, T y, T r, T top, T bottom, T h): Figure<T>(x, y, r), top(top), bottom(bottom), h(h) {}
    Trapezoid(const Trapezoid& other): Figure<T>(other), top(other.top), bottom(other.bottom), h(other.h) {}
    double area() const override {
        return (top + bottom) * h / 2.0;
    }
    void printVertices(std::ostream& out) const override{
    T center_x = this->center->getx();
    T center_y = this->center->gety();
        
    T top_half = top / 2;
        T bottom_half = bottom / 2;
        T half_height = h / 2;
        
        out << "(" << center_x - bottom_half << ", " << center_y - half_height << ") ";
        out << "(" << center_x + bottom_half << ", " << center_y - half_height << ") ";
        out << "(" << center_x + top_half << ", " << center_y + half_height << ") ";
        out << "(" << center_x - top_half << ", " << center_y + half_height << ")";
        out << std::endl;     
    
    }
    void readData(std::istream& input) override {
        T x, y, radius, top, bottom, h;
        input >> x >> y >> radius >> top >> bottom >> h;
        this->center = std::make_unique<Point<T>>(x, y);
        this->radius = radius;
        this->top = top;
        this->bottom = bottom;
        this->h = h;
    }
    bool operator==(const Figure<T>& other) const override {
    if (typeid(*this) != typeid(other)) {
        return false;
    }
    const Trapezoid& otherTrap = static_cast<const Trapezoid&>(other);
    return Figure<T>::operator==(other) && 
           top == otherTrap.top && 
           bottom == otherTrap.bottom && 
           h == otherTrap.h;
}
};
#endif