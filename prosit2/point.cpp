#include "Point.hpp"
#include <cmath>

Point::Point(double x, double y) : x(x), y(y) {}

double Point::distance(const Point& other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return std::sqrt(dx*dx + dy*dy);
}
