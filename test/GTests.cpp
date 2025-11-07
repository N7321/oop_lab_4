#include "../include/figure.h"
#include "../include/array.h"
#include <gtest/gtest.h>
#include <memory>

using namespace std;

// Тест 1: Создание Point
TEST(PointTest, CreationAndEquality) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(1.0, 2.0);
    Point<double> p3(3.0, 4.0);
    
    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
    EXPECT_DOUBLE_EQ(p1.getx(), 1.0);
    EXPECT_DOUBLE_EQ(p1.gety(), 2.0);
}

// Тест 2: Создание Square и вычисление площади
TEST(SquareTest, AreaCalculation) {
    auto square = make_shared<Square<double>>(0, 0, 5);
    
    // Площадь квадрата: 2 * radius²
    EXPECT_DOUBLE_EQ(square->area(), 50.0);  // 2 * 5 * 5 = 50
    EXPECT_TRUE(square->area() > 0);
}

// Тест 3: Создание Rectangle
TEST(RectangleTest, AreaCalculation) {
    auto rect = make_shared<Rectangle<double>>(0, 0, 5, 2.0);
    
    double area = rect->area();
    EXPECT_TRUE(area > 0);
    EXPECT_TRUE(area < 100);  // Проверяем что площадь разумная
}

// Тест 4: Создание Trapezoid
TEST(TrapezoidTest, AreaCalculation) {
    auto trap = make_shared<Trapezoid<double>>(0, 0, 5, 3.0, 7.0, 4.0);
    
    // Площадь трапеции: (a + b) * h / 2
    double expected_area = (3.0 + 7.0) * 4.0 / 2.0;
    EXPECT_DOUBLE_EQ(trap->area(), expected_area);
}

// Тест 5: Добавление и удаление в Array
TEST(ArrayTest, AddAndRemove) {
    Array<shared_ptr<Figure<double>>> figures;
    
    EXPECT_EQ(figures.count(), 0);
    
    figures.add(make_shared<Square<double>>(0, 0, 1));
    figures.add(make_shared<Rectangle<double>>(1, 1, 2, 1.5));
    
    EXPECT_EQ(figures.count(), 2);
    
    figures.remove(0);
    EXPECT_EQ(figures.count(), 1);
}

// Тест 6: Вычисление общей площади
TEST(ArrayTest, TotalArea) {
    Array<shared_ptr<Figure<double>>> figures;
    
    figures.add(make_shared<Square<double>>(0, 0, 1));    // Площадь: 2 * 1² = 2
    figures.add(make_shared<Square<double>>(0, 0, 2));    // Площадь: 2 * 2² = 8
    
    double total = figures.allSquare();
    EXPECT_DOUBLE_EQ(total, 10.0);  // 2 + 8 = 10
}
int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}