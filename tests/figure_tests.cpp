#include "Trapezoid.h"
#include "Rhombus.h"
#include "Pentagon.h"
#include "FigureArray.h"
#include <gtest/gtest.h>

TEST(Trapezoid, RectangleArea) {
    Trapezoid t({{0,0}, {2,0}, {2,1}, {0,1}});
    EXPECT_NEAR(t.area(), 2.0, 0.01);
}

TEST(Trapezoid, Center) {
    Trapezoid t({{0,0}, {2,0}, {2,1}, {0,1}});
    Point c = t.center();
    EXPECT_NEAR(c.x, 1.0, 0.01);
    EXPECT_NEAR(c.y, 0.5, 0.01);
}

TEST(Rhombus, SquareArea) {
    Rhombus r;
    r.pts = {{0,0}, {1,0}, {1,1}, {0,1}};
    EXPECT_NEAR(r.area(), 1.0, 0.01);
}

TEST(Rhombus, Center) {
    Rhombus r;
    r.pts = {{0,0}, {1,0}, {1,1}, {0,1}};
    Point c = r.center();
    EXPECT_NEAR(c.x, 0.5, 0.01);
    EXPECT_NEAR(c.y, 0.5, 0.01);
}

TEST(Pentagon, Area) {
    Pentagon p({{1,0}, {0.3,0.95}, {-0.8,0.6}, {-0.8,-0.6}, {0.3,-0.95}});
    double area = p.area();
    EXPECT_GT(area, 2.0);
    EXPECT_LT(area, 3.0);
}

TEST(FigureArray, AddAndTotal) {
    FigureArray arr;

    arr.add(std::make_unique<Trapezoid>(std::vector<Point>{{0,0}, {1,0}, {1,1}, {0,1}}));

    auto rh = std::make_unique<Rhombus>();
    rh->pts = {{0,0}, {1,0}, {0,1}, {-1,0}};
    arr.add(std::move(rh));

    arr.add(std::make_unique<Pentagon>(std::vector<Point>{{1,0}, {0.3,0.95}, {-0.8,0.6}, {-0.8,-0.6}, {0.3,-0.95}}));

    EXPECT_GT(arr.totalArea(), 4.0);
}

TEST(FigureArray, Remove) {
    FigureArray arr;
    arr.add(std::make_unique<Trapezoid>(std::vector<Point>{{0,0}, {1,0}, {1,1}, {0,1}}));
    EXPECT_EQ(arr.size(), 1);
    arr.remove(0);
    EXPECT_EQ(arr.size(), 0);
}

TEST(Figure, CastToDouble) {
    Trapezoid t({{0,0}, {2,0}, {2,1}, {0,1}});
    double area = static_cast<double>(t);
    EXPECT_NEAR(area, 2.0, 0.01);
}