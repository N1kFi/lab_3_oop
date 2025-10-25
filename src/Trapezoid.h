#pragma once
#include "Figure.h"
#include <stdexcept>

class Trapezoid : public Figure {
    std::vector<Point> vertices;

public:
    Trapezoid() = default;
    explicit Trapezoid(const std::vector<Point>& pts) : vertices(pts) {
        if (pts.size() != 4)
            throw std::invalid_argument("Trapezoid needs 4 points");
    }

    Point center() const override {
        double sum_x = 0, sum_y = 0;
        for (const auto& p : vertices) {
            sum_x += p.x;
            sum_y += p.y;
        }
        return Point(sum_x / 4.0, sum_y / 4.0);
    }

    double area() const override {
        double s = 0;
        size_t n = vertices.size();
        for (size_t i = 0; i < n; ++i) {
            size_t j = (i + 1) % n;
            s += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
        }
        return std::abs(s) / 2.0;
    }

    void print(std::ostream& out) const override {
        for (size_t i = 0; i < vertices.size(); ++i) {
            if (i) out << " ";
            out << vertices[i];
        }
    }

    void read(std::istream& in) override {
        vertices.resize(4);
        for (auto& p : vertices)
            in >> p;
    }

    bool operator==(const Figure& other) const override {
        auto* o = dynamic_cast<const Trapezoid*>(&other);
        return o && vertices == o->vertices;
    }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<Trapezoid>(*this);
    }
};
