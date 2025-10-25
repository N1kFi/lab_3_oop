#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x_val, double y_val) : x(x_val), y(y_val) {}

    // Добавляем оператор == для Point
    bool operator==(const Point& other) const {
        const double eps = 1e-9;
        return std::abs(x - other.x) < eps && std::abs(y - other.y) < eps;
    }
};

std::ostream& operator<<(std::ostream& out, const Point& p);
std::istream& operator>>(std::istream& in, Point& p);

class Figure {
public:
    virtual ~Figure() = default;

    // Возвращает центр фигуры
    virtual Point center() const = 0;
    virtual double area() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;

    virtual bool operator==(const Figure& other) const = 0;
    virtual std::unique_ptr<Figure> clone() const = 0;

    explicit operator double() const {
        return area();
    }
};

std::ostream& operator<<(std::ostream& out, const Figure& fig);
std::istream& operator>>(std::istream& in, Figure& fig);