#include "Figure.h"
#include <cmath>

std::ostream& operator<<(std::ostream& out, const Point& p) {
    out << p.x << " " << p.y;
    return out;
}

std::istream& operator>>(std::istream& in, Point& p) {
    in >> p.x >> p.y;
    return in;
}

std::ostream& operator<<(std::ostream& out, const Figure& fig) {
    fig.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Figure& fig) {
    fig.read(in);
    return in;
}
