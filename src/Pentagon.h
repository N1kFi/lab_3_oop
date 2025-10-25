#pragma once
#include "Figure.h"
#include <stdexcept>
#include <cmath>

class Pentagon : public Figure {
    std::vector<Point> vertices;

public:
    Pentagon() = default;
    explicit Pentagon(const std::vector<Point>& points) {
        if (points.size() != 5) {
            throw std::invalid_argument("Pentagon must have 5 vertices");
        }
        vertices = points;
    }

    Point center() const override {
        double sum_x = 0.0, sum_y = 0.0;
        for (size_t i = 0; i < vertices.size(); ++i) {
            sum_x += vertices[i].x;
            sum_y += vertices[i].y;
        }
        return Point(sum_x / 5.0, sum_y / 5.0);
    }

    double area() const override {
        double area_val = 0.0;
        size_t n = vertices.size();
        for (size_t i = 0; i < n; ++i) {
            size_t j = (i + 1) % n;
            area_val += vertices[i].x * vertices[j].y;
            area_val -= vertices[j].x * vertices[i].y;
        }
        return std::abs(area_val) / 2.0;
    }

    void print(std::ostream& out) const override {
        for (size_t i = 0; i < vertices.size(); ++i) {
            if (i > 0) out << " ";
            out << vertices[i];
        }
    }

    void read(std::istream& in) override {
        vertices.resize(5);
        for (auto& p : vertices) {
            in >> p;
        }
    }

    bool operator==(const Figure& other) const override {
        const Pentagon* p = dynamic_cast<const Pentagon*>(&other);
        return p && vertices == p->vertices;
    }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<Pentagon>(*this);
    }
};
