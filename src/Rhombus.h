#pragma once
#include "Figure.h"
#include <cmath>

class Rhombus : public Figure {
public:
    std::vector<Point> pts;

    Rhombus() { pts.resize(4); }

    Point center() const override {
        double cx = 0, cy = 0;
        for (int i = 0; i < 4; i++) {
            cx += pts[i].x;
            cy += pts[i].y;
        }
        return Point(cx / 4, cy / 4);
    }

    double area() const override {
        double a = 0;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            a += pts[i].x * pts[j].y - pts[j].x * pts[i].y;
        }
        return fabs(a) / 2.0;
    }

    void print(std::ostream& os) const override {
        for (int i = 0; i < 4; ++i) {
            if (i > 0) os << " ";
            os << pts[i];
        }
    }

    void read(std::istream& is) override {
        for (int i = 0; i < 4; i++)
            is >> pts[i];
    }

    bool operator==(const Figure& other) const override {
        const Rhombus* r = dynamic_cast<const Rhombus*>(&other);
        if (!r) return false;
        for (int i = 0; i < 4; i++)
            if (fabs(pts[i].x - r->pts[i].x) > 1e-6 || fabs(pts[i].y - r->pts[i].y) > 1e-6)
                return false;
        return true;
    }

    std::unique_ptr<Figure> clone() const override {
        return std::make_unique<Rhombus>(*this);
    }
};
