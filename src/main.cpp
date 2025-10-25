#include "Trapezoid.h"
#include "Rhombus.h"
#include "Pentagon.h"
#include "FigureArray.h"
#include <iostream>
#include <string>
#include <memory>

int main() {
    FigureArray collection;
    std::string type;

    std::cout << "Figures: trapezoid, rhombus, pentagon. Type 'done' to finish.\n";

    while (std::cin >> type && type != "done") {
        std::unique_ptr<Figure> fig;

        if (type == "trapezoid") {
            fig = std::make_unique<Trapezoid>();
        } else if (type == "rhombus") {
            fig = std::make_unique<Rhombus>();
        } else if (type == "pentagon") {
            fig = std::make_unique<Pentagon>();
        } else {
            std::cout << "Unknown: " << type << "\n";
            continue;
        }

        try {
            fig->read(std::cin);
            collection.add(std::move(fig));
        } catch (...) {
            std::cout << "Failed to read figure.\n";
        }
    }

    collection.printAll();
    std::cout << "Total area: " << collection.totalArea() << "\n";

    if (collection.size() > 0) {
        collection.remove(0);
        std::cout << "After removing first: " << collection.totalArea() << "\n";
    }

    return 0;
}
