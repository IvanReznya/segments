#include "check.h"
#include "geometry/intersections.h"
#include <cmath>
using namespace geometry;
int main() {
    auto p = intersectSegments({0, 0}, {4, 4}, {0, 4}, {4, 0});
    check(p.kind == IntersectionKind::Point && p.first.x == 2 && p.first.y == 2, "proper crossing");
    check(intersectSegments({0, 0}, {4, 0}, {0, 1}, {4, 1}).kind == IntersectionKind::None,
          "parallel");
    p = intersectSegments({4, 0}, {0, 0}, {2, 0}, {6, 0});
    check(p.kind == IntersectionKind::Overlap && p.first.x == 2 && p.second.x == 4,
          "reversed overlap");
    check(intersectSegments({0, 0}, {1, 0}, {1, 0}, {2, 1}).kind == IntersectionKind::Point,
          "endpoint");
    check(intersectSegments({0, 0}, {1, 0}, {2, 0}, {3, 0}).kind == IntersectionKind::None,
          "collinear separate");
    check(intersectSegments({1, 0}, {1, 0}, {0, 0}, {2, 0}).kind == IntersectionKind::Point,
          "point on segment");
    check(intersectSegments({1, 1}, {1, 1}, {0, 0}, {2, 0}).kind == IntersectionKind::None,
          "point off segment");
    check(intersectSegments({1, 1}, {1, 1}, {1, 1}, {1, 1}).kind == IntersectionKind::Point,
          "equal points");
    check(intersectSegments({1, 1}, {1, 1}, {2, 2}, {2, 2}).kind == IntersectionKind::None,
          "distinct points");
    p = intersectSegments({0, 4}, {0, 0}, {0, 1}, {0, 3});
    check(p.kind == IntersectionKind::Overlap && p.first.y == 1 && p.second.y == 3,
          "vertical containment");
    check(intersectSegments({0, 0}, {1, 0}, {2, -1}, {2, 1}).kind == IntersectionKind::None,
          "lines cross outside segment");
    std::cout << "Intersections: all checks passed\n";
}
