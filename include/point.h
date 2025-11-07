#ifndef POINT_H
#define POINT_H


#include <type_traits>
#include <concepts>
#include <ostream>
#include "concept.h"


template<Scalar T>
class Point{
    private:
    T x, y;
    public:
    Point(T x, T y) : x(x), y(y) {}
    T getx() const{
        return x;
    }
    T gety() const{
        return y;
    }
    void setx(T x){
        this->x = x;
    }
    void sety(T y){
        this->y = y;
    }
    bool operator==(const Point& other) const{
        return x == other.x && y == other.y;
    }
    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& out, Point& p){
        out << "(" << p.x << ", " << p.y << ")";
        return out; 
    }
};
#endif