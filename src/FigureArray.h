#pragma once
#include "Figure.h"
#include <vector>
#include <memory>
#include <iostream>

class FigureArray {
    std::vector<std::unique_ptr<Figure>> figures;

public:
    void add(std::unique_ptr<Figure> fig) {
        if (fig)
            figures.push_back(std::move(fig));
    }

    void remove(size_t idx) {
        if (idx < figures.size()) {
            figures.erase(figures.begin() + idx);
        }
    }

    size_t size() const {
        return figures.size();
    }

    double totalArea() const {
        double total = 0;
        for (const auto& f : figures) {
            total += f->area();
        }
        return total;
    }

    void printAll() const {
        for (size_t i = 0; i < figures.size(); ++i) {
            Point c = figures[i]->center();
            std::cout << "Figure " << i << ": center=(" << c.x << "," << c.y
                      << ") area=" << figures[i]->area() << "\n";
        }
    }
};
