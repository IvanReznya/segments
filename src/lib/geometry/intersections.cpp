#include "geometry/intersections.h"
#include <algorithm>
#include <cmath>
namespace geometry {
namespace {
long double cross(Point a, Point b, Point c) {
    return (static_cast<long double>(b.x) - a.x) * (static_cast<long double>(c.y) - a.y) -
           (static_cast<long double>(b.y) - a.y) * (static_cast<long double>(c.x) - a.x);
}
bool on(Point a, Point b, Point p) {
    return cross(a, b, p) == 0 && p.x >= std::min(a.x, b.x) && p.x <= std::max(a.x, b.x) &&
           p.y >= std::min(a.y, b.y) && p.y <= std::max(a.y, b.y);
}
bool less(Point a, Point b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}
} // namespace
Intersection intersectSegments(Point a, Point b, Point c, Point d) {
    auto u = cross(a, b, c), v = cross(a, b, d), w = cross(c, d, a), z = cross(c, d, b);
    if (u == 0 && v == 0 && w == 0 && z == 0) {
        if (less(b, a))
            std::swap(a, b);
        if (less(d, c))
            std::swap(c, d);
        Point lo = less(a, c) ? c : a, hi = less(b, d) ? b : d;
        if (less(hi, lo))
            return {};
        return {less(lo, hi) ? IntersectionKind::Overlap : IntersectionKind::Point, lo, hi};
    }
    if (u == 0 && on(a, b, c))
        return {IntersectionKind::Point, c, c};
    if (v == 0 && on(a, b, d))
        return {IntersectionKind::Point, d, d};
    if (w == 0 && on(c, d, a))
        return {IntersectionKind::Point, a, a};
    if (z == 0 && on(c, d, b))
        return {IntersectionKind::Point, b, b};
    if ((u > 0) == (v > 0) || (w > 0) == (z > 0))
        return {};
    long double t = w / (w - z);
    Point p{double(a.x + t * (static_cast<long double>(b.x) - a.x)),
            double(a.y + t * (static_cast<long double>(b.y) - a.y))};
    return {IntersectionKind::Point, p, p};
}
} // namespace geometry
