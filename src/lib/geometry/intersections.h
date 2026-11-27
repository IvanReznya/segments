#pragma once
#include "geometry/point.h"
namespace geometry {
enum class IntersectionKind { None, Point, Overlap };
struct Intersection {
    IntersectionKind kind = IntersectionKind::None;
    Point first{}, second{};
};
Intersection intersectSegments(Point a, Point b, Point c, Point d);
} // namespace geometry
