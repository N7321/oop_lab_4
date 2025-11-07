#include "include/figure.h"
#include "include/array.h"
#include <iostream>
#include <memory>

using namespace std;

int main() {
    cout << "Сегодня мы покажем вам как можем работать с фигуами:)" << endl;
    Array<shared_ptr<Figure<double>>> figures;
    
    cout << "Сколько места вначале: " << figures.getCapacity() << endl;
    cout << "\nДобавляем фигуры в массив:" << endl;
    
    figures.add(make_shared<Square<double>>(0, 0, 5));
    cout << "- Квадрат с центром (0,0) и радиусом 5" << endl;
    
    figures.add(make_shared<Rectangle<double>>(2, 2, 3, 1.5));
    cout << "- Прямоугольник с центром (2,2) и радиусом 3" << endl;
    
    figures.add(make_shared<Trapezoid<double>>(4, 4, 4, 0.6, 1.2, 2.0));
    cout << "- Трапеция с центром (4,4) и радиусом 4" << endl;
    
    for (int i = 0; i < 8; ++i) {
        figures.add(make_shared<Square<double>>(i, i, i+1));
    }
    
    cout << "Вместимость массива сейчас это " << figures.getCapacity() << endl;
    cout << "СКолько фигур в массиве: " << figures.count() << endl;
    
    cout << "\nИнформация о всех фигурах:" << endl;
    figures.showAll();
    
    cout << "\nГеометрические центры фигур:" << endl;
    figures.showCenters();
    cout << "\nПлощади фигур:" << endl;
    figures.showSquares();
    

    cout << "\nОбщая площадь всех фигур: " << figures.allSquare() << endl;
    
    cout << "\nУдаляем фигуру с индексом 1:" << endl;
    figures.remove(1);
    cout << "Теперь фигур: " << figures.count() << endl;
    cout << "Оставшиеся фигуры:" << endl;
    figures.showAll();
    
    cout << "\nДемонстрация оператора []:" << endl;
    if (figures.count() > 0) {
        cout << "Первая фигура: " << endl;
        cout << *figures[0] << endl;
    }
    
    return 0;
}