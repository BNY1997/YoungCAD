// test_curves.cpp -- unit tests for Line, Circle, Arc, Spline, Polyline

#include "TestRunner.h"

#include <YoungCAD/Line.h>
#include <YoungCAD/Circle.h>
#include <YoungCAD/Arc.h>
#include <YoungCAD/Spline.h>
#include <YoungCAD/Polyline.h>

#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
using namespace youngcad;

static const double EPS  = 1e-6;
static const double EPS2 = 1e-4;

// ============================================================
// Line
// ============================================================
TEST_CASE("Line: construction from two points") {
    Line L(Point(0,0,0), Point(1,0,0));
    REQUIRE_NEAR(L.length(), 1.0, EPS);
    REQUIRE_NEAR(L.firstParam(), 0.0, EPS);
    REQUIRE_NEAR(L.lastParam(), 1.0, EPS);
}

TEST_CASE("Line: coincident points throws") {
    REQUIRE_THROWS(Line(Point(1,1,1), Point(1,1,1)));
}

TEST_CASE("Line: construction from origin+dir+length") {
    Line L(Point(0,0,0), Vector(1,0,0), 5.0);
    REQUIRE_NEAR(L.length(), 5.0, EPS);
    REQUIRE(L.endPoint().isEqual(Point(5,0,0), EPS));
}

TEST_CASE("Line: pointAt") {
    Line L(Point(0,0,0), Point(4,0,0));
    REQUIRE(L.pointAt(0.0).isEqual(Point(0,0,0), EPS));
    REQUIRE(L.pointAt(2.0).isEqual(Point(2,0,0), EPS));
    REQUIRE(L.pointAt(4.0).isEqual(Point(4,0,0), EPS));
}

TEST_CASE("Line: tangentAt is constant") {
    Line L(Point(0,0,0), Point(1,1,0));
    Vector t0 = L.tangentAt(0.0);
    Vector t1 = L.tangentAt(0.5);
    REQUIRE(t0 == t1);
    REQUIRE_NEAR(t0.magnitude(), 1.0, EPS);
}

TEST_CASE("Line: closestPoint") {
    Line L(Point(0,0,0), Point(4,0,0));
    REQUIRE(L.closestPoint(Point(2,3,0)).isEqual(Point(2,0,0), EPS));
    // Before start
    REQUIRE(L.closestPoint(Point(-1,0,0)).isEqual(Point(0,0,0), EPS));
    // After end
    REQUIRE(L.closestPoint(Point(10,0,0)).isEqual(Point(4,0,0), EPS));
}

TEST_CASE("Line: closestParam") {
    Line L(Point(0,0,0), Point(4,0,0));
    REQUIRE_NEAR(L.closestParam(Point(2,3,0)), 2.0, EPS);
}

TEST_CASE("Line: trim") {
    Line L(Point(0,0,0), Point(10,0,0));
    auto t = L.trim(2.0, 7.0);
    REQUIRE_NEAR(t->length(), 5.0, EPS2);
    REQUIRE(t->pointAt(t->firstParam()).isEqual(Point(2,0,0), EPS));
}

TEST_CASE("Line: reversed") {
    Line L(Point(0,0,0), Point(5,0,0));
    auto r = L.reversed();
    REQUIRE(r->pointAt(r->firstParam()).isEqual(Point(5,0,0), EPS));
    REQUIRE(r->pointAt(r->lastParam()).isEqual(Point(0,0,0), EPS));
}

TEST_CASE("Line: offset") {
    Line L(Point(0,0,0), Point(5,0,0));
    auto off = L.offset(2.0, Vector(0,0,1));  // offset in XY plane (normal=Z)
    // offset direction = Z x X = Y
    REQUIRE(off->pointAt(off->firstParam()).isEqual(Point(0,2,0), EPS));
}

TEST_CASE("Line: extend start") {
    Line L(Point(0,0,0), Point(4,0,0));
    auto ext = L.extend(-2.0);  // extend start back by 2
    REQUIRE_NEAR(ext->length(), 6.0, EPS2);
}

TEST_CASE("Line: explode returns self") {
    Line L(Point(0,0,0), Point(1,0,0));
    auto parts = L.explode();
    REQUIRE(parts.size() == 1);
    REQUIRE_NEAR(parts[0]->length(), 1.0, EPS2);
}

TEST_CASE("Line: transformed") {
    Line L(Point(0,0,0), Point(1,0,0));
    auto t = L.transformed(Matrix::translation(5,0,0));
    REQUIRE(t->pointAt(t->firstParam()).isEqual(Point(5,0,0), EPS));
    REQUIRE(t->pointAt(t->lastParam()).isEqual(Point(6,0,0), EPS));
}

TEST_CASE("Line: projected onto plane") {
    Line L(Point(0,0,1), Point(1,0,1));
    Plane xy(Point(0,0,0), Vector(0,0,1));
    auto proj = L.projected(xy);
    REQUIRE_NEAR(proj->pointAt(proj->firstParam()).z(), 0.0, EPS);
}

TEST_CASE("Line: boundBox") {
    Line L(Point(1,2,3), Point(4,5,6));
    BoundBox bb = L.boundBox();
    REQUIRE(bb.isValid());
    REQUIRE_NEAR(bb.minPt().x(), 1.0, EPS);
    REQUIRE_NEAR(bb.maxPt().x(), 4.0, EPS);
}

TEST_CASE("Line: discretize by count") {
    Line L(Point(0,0,0), Point(4,0,0));
    auto pts = L.discretize(5);
    REQUIRE(pts.size() == 5);
    REQUIRE(pts.front().isEqual(Point(0,0,0), EPS));
    REQUIRE(pts.back().isEqual(Point(4,0,0), EPS));
}

TEST_CASE("Line: discretize by deflection returns endpoints only") {
    Line L(Point(0,0,0), Point(4,0,0));
    auto pts = L.discretize(0.1);
    REQUIRE(pts.size() == 2);  // straight line, no deflection
}

TEST_CASE("Line: split") {
    Line L(Point(0,0,0), Point(4,0,0));
    auto [a, b] = L.split(2.0);
    REQUIRE_NEAR(a->length(), 2.0, EPS2);
    REQUIRE_NEAR(b->length(), 2.0, EPS2);
}

// ============================================================
// Circle
// ============================================================
TEST_CASE("Circle: construction") {
    Circle C(Point(0,0,0), Vector(0,0,1), 2.0);
    REQUIRE_NEAR(C.radius(), 2.0, EPS);
    REQUIRE(C.center().isEqual(Point(0,0,0), EPS));
}

TEST_CASE("Circle: length is 2*pi*r") {
    Circle C(Point(0,0,0), Vector(0,0,1), 3.0);
    REQUIRE_NEAR(C.length(), 2.0 * M_PI * 3.0, EPS2);
}

TEST_CASE("Circle: pointAt at 0 and 2pi") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    // param=0 and param=2pi should be the same point
    REQUIRE(C.pointAt(0.0).isEqual(C.pointAt(2*M_PI), EPS));
}

TEST_CASE("Circle: tangent is perpendicular to radius") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    const double angles[] = {0.0, M_PI/4, M_PI/2, M_PI};
    for (double t : angles) {
        Point  pt = C.pointAt(t);
        Vector tan = C.tangentAt(t);
        Vector rad = (pt - C.center());
        REQUIRE_NEAR(rad.dot(tan), 0.0, 1e-5);
    }
}

TEST_CASE("Circle: closestPoint on circle") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    // Point far from circle in X direction
    Point cp = C.closestPoint(Point(5,0,0));
    REQUIRE_NEAR(cp.distanceTo(Point(1,0,0)), 0.0, EPS2);
}

TEST_CASE("Circle: trim returns Arc") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    auto arc = C.trim(0.0, M_PI/2.0);
    REQUIRE_NEAR(arc->length(), M_PI/2.0, EPS2);
}

TEST_CASE("Circle: boundBox") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    BoundBox bb = C.boundBox();
    REQUIRE(bb.isValid());
    REQUIRE_NEAR(bb.sizeX(), 2.0, EPS2);
    REQUIRE_NEAR(bb.sizeY(), 2.0, EPS2);
}

TEST_CASE("Circle: discretize by count") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    auto pts = C.discretize(8);
    REQUIRE(pts.size() == 8);
    // All points should be on the circle
    for (const auto& p : pts)
        REQUIRE_NEAR(p.distanceTo(Point(0,0,0)), 1.0, EPS2);
}

TEST_CASE("Circle: discretize by deflection") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    auto pts = C.discretize(0.01);
    REQUIRE(pts.size() >= 4);  // at least 4 points for a circle
}

TEST_CASE("Circle: reversed") {
    Circle C(Point(0,0,0), Vector(0,0,1), 1.0);
    auto rev = C.reversed();
    REQUIRE_NEAR(rev->length(), 2.0*M_PI, EPS2);
}

TEST_CASE("Circle: offset increases radius") {
    Circle C(Point(0,0,0), Vector(0,0,1), 2.0);
    auto off = C.offset(1.0, Vector(0,0,1));
    REQUIRE_NEAR(off->length(), 2.0*M_PI*3.0, EPS2);
}

// ============================================================
// Arc
// ============================================================
TEST_CASE("Arc: construction from angles") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI/2.0);
    REQUIRE_NEAR(A.radius(), 1.0, EPS);
    REQUIRE_NEAR(A.length(), M_PI/2.0, EPS2);
}

TEST_CASE("Arc: construction from 3 points") {
    Arc A = Arc::fromThreePoints(Point(1,0,0), Point(0,1,0), Point(-1,0,0));
    REQUIRE_NEAR(A.radius(), 1.0, EPS2);
    REQUIRE_NEAR(A.length(), M_PI, EPS2);
}

TEST_CASE("Arc: pointAt at start and end") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI);
    REQUIRE_NEAR(A.pointAt(A.firstParam()).distanceTo(A.center()), 1.0, EPS2);
    REQUIRE_NEAR(A.pointAt(A.lastParam()).distanceTo(A.center()), 1.0, EPS2);
}

TEST_CASE("Arc: trim") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI);
    auto t = A.trim(0.0, M_PI/2.0);
    REQUIRE_NEAR(t->length(), M_PI/2.0, EPS2);
}

TEST_CASE("Arc: reversed") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI/2.0);
    auto r = A.reversed();
    REQUIRE_NEAR(r->length(), A.length(), EPS2);
    REQUIRE(r->pointAt(r->firstParam()).isEqual(A.pointAt(A.lastParam()), EPS2));
}

TEST_CASE("Arc: offset") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI/2.0);
    auto off = A.offset(1.0, Vector(0,0,1));
    REQUIRE_NEAR(off->length(), (M_PI/2.0)*2.0, EPS2);
}

TEST_CASE("Arc: boundBox") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI/2.0);
    BoundBox bb = A.boundBox();
    REQUIRE(bb.isValid());
    REQUIRE(bb.sizeX() > 0 && bb.sizeY() > 0);
}

TEST_CASE("Arc: discretize by count") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI);
    auto pts = A.discretize(5);
    REQUIRE(pts.size() == 5);
    for (const auto& p : pts)
        REQUIRE_NEAR(p.distanceTo(A.center()), 1.0, EPS2);
}

TEST_CASE("Arc: explode returns self") {
    Arc A(Point(0,0,0), Vector(0,0,1), 1.0, 0.0, M_PI/2.0);
    auto parts = A.explode();
    REQUIRE(parts.size() == 1);
}

// ============================================================
// Spline
// ============================================================
TEST_CASE("Spline: throughPoints") {
    std::vector<Point> pts = {Point(0,0,0), Point(1,1,0), Point(2,0,0), Point(3,1,0)};
    Spline S = Spline::throughPoints(pts);
    REQUIRE_NEAR(S.pointAt(S.firstParam()).distanceTo(pts.front()), 0.0, EPS2);
    REQUIRE_NEAR(S.pointAt(S.lastParam()).distanceTo(pts.back()), 0.0, EPS2);
}

TEST_CASE("Spline: length is positive") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(5,0,0)});
    REQUIRE(S.length() > 0.0);
}

TEST_CASE("Spline: paramAtLength roundtrip") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(1,1,0), Point(2,0,0)});
    const double L = S.length();
    double t = S.paramAtLength(L/2.0);
    REQUIRE_NEAR(S.lengthAtParam(t), L/2.0, EPS2);
}

TEST_CASE("Spline: closestPoint") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(5,0,0)});
    // Nearly-straight spline; closest point to (2.5, 1, 0) should be near (2.5, 0, 0)
    Point cp = S.closestPoint(Point(2.5, 1, 0));
    REQUIRE_NEAR(cp.y(), 0.0, EPS2);
}

TEST_CASE("Spline: trim") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(1,0,0), Point(2,0,0)});
    double t0 = S.firstParam(), t1 = S.lastParam();
    auto trimmed = S.trim(t0, (t0+t1)*0.5);
    REQUIRE(trimmed->length() < S.length());
}

TEST_CASE("Spline: reversed") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(1,0,0), Point(2,0,0)});
    auto rev = S.reversed();
    REQUIRE_NEAR(rev->pointAt(rev->firstParam()).distanceTo(S.pointAt(S.lastParam())), 0.0, EPS2);
}

TEST_CASE("Spline: boundBox") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(1,1,0), Point(2,0,0)});
    BoundBox bb = S.boundBox();
    REQUIRE(bb.isValid());
    REQUIRE(bb.sizeX() > 0.0);
}

TEST_CASE("Spline: discretize by count") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(2,0,0)});
    auto pts = S.discretize(5);
    REQUIRE(pts.size() == 5);
}

TEST_CASE("Spline: discretize by deflection") {
    Spline S = Spline::throughPoints({Point(0,0,0), Point(1,1,0), Point(2,0,0)});
    auto pts = S.discretize(0.01);
    REQUIRE(pts.size() >= 2);
}

// ============================================================
// Polyline (pure line segments)
// ============================================================
TEST_CASE("Polyline: construction from points") {
    Polyline P({Point(0,0,0), Point(3,0,0), Point(3,4,0)});
    REQUIRE_NEAR(P.length(), 7.0, EPS);
    REQUIRE(P.nbVertices() == 3);
    REQUIRE(P.nbSegments() == 2);
}

TEST_CASE("Polyline: needs at least 2 points") {
    REQUIRE_THROWS(Polyline({Point(0,0,0)}));
}

TEST_CASE("Polyline: pointAt along straight segments") {
    Polyline P({Point(0,0,0), Point(4,0,0), Point(4,3,0)});
    REQUIRE(P.pointAt(0.0).isEqual(Point(0,0,0), EPS));
    REQUIRE(P.pointAt(2.0).isEqual(Point(2,0,0), EPS));
    REQUIRE(P.pointAt(4.0).isEqual(Point(4,0,0), EPS));
    REQUIRE(P.pointAt(5.5).isEqual(Point(4,1.5,0), EPS));
}

TEST_CASE("Polyline: tangentAt") {
    Polyline P({Point(0,0,0), Point(4,0,0), Point(4,3,0)});
    Vector t0 = P.tangentAt(1.0);
    REQUIRE_NEAR(t0.x(), 1.0, EPS);
    REQUIRE_NEAR(t0.y(), 0.0, EPS);
    Vector t1 = P.tangentAt(5.0);
    REQUIRE_NEAR(t1.x(), 0.0, EPS);
    REQUIRE_NEAR(t1.y(), 1.0, EPS);
}

TEST_CASE("Polyline: closestPoint") {
    Polyline P({Point(0,0,0), Point(4,0,0)});
    REQUIRE(P.closestPoint(Point(2,5,0)).isEqual(Point(2,0,0), EPS));
    REQUIRE(P.closestPoint(Point(-1,0,0)).isEqual(Point(0,0,0), EPS));
}

TEST_CASE("Polyline: trim") {
    Polyline P({Point(0,0,0), Point(4,0,0), Point(4,3,0)});
    auto t = P.trim(1.0, 5.0);
    REQUIRE_NEAR(t->length(), 4.0, EPS2);
}

TEST_CASE("Polyline: reversed") {
    Polyline P({Point(0,0,0), Point(4,0,0)});
    auto r = P.reversed();
    REQUIRE(r->pointAt(r->firstParam()).isEqual(Point(4,0,0), EPS));
    REQUIRE(r->pointAt(r->lastParam()).isEqual(Point(0,0,0), EPS));
}

TEST_CASE("Polyline: explode into Lines") {
    Polyline P({Point(0,0,0), Point(1,0,0), Point(1,1,0)});
    auto parts = P.explode();
    REQUIRE(parts.size() == 2);
    REQUIRE(parts[0]->typeName() == "Line");
    REQUIRE_NEAR(parts[0]->length(), 1.0, EPS2);
}

TEST_CASE("Polyline: boundBox") {
    Polyline P({Point(1,2,3), Point(4,5,6)});
    BoundBox bb = P.boundBox();
    REQUIRE(bb.isValid());
    REQUIRE_NEAR(bb.minPt().x(), 1.0, EPS);
    REQUIRE_NEAR(bb.maxPt().z(), 6.0, EPS);
}

TEST_CASE("Polyline: discretize by count") {
    Polyline P({Point(0,0,0), Point(4,0,0)});
    auto pts = P.discretize(5);
    REQUIRE(pts.size() == 5);
    REQUIRE(pts.front().isEqual(Point(0,0,0), EPS));
    REQUIRE(pts.back().isEqual(Point(4,0,0), EPS));
}

// ============================================================
// Polyline with bulge (arc segments)
// ============================================================
TEST_CASE("Polyline bulge: semicircle") {
    // P1=(0,0,0), P2=(1,0,0), bulge=1.0 => semicircle (CCW), radius=0.5
    Polyline P({Point(0,0,0), Point(1,0,0)}, {1.0});
    // Arc length = pi * r = pi * 0.5
    REQUIRE_NEAR(P.length(), M_PI * 0.5, EPS2);
}

TEST_CASE("Polyline bulge: pointAt on arc") {
    // Semicircle with bulge=1 from (0,0,0) to (1,0,0); center at (0.5,0,0), r=0.5
    Polyline P({Point(0,0,0), Point(1,0,0)}, {1.0});
    // Midpoint of arc should be at top of semicircle: (0.5, 0.5, 0)
    const double half = P.length() / 2.0;
    Point mid = P.pointAt(half);
    REQUIRE_NEAR(mid.x(), 0.5, EPS2);
    REQUIRE_NEAR(mid.y(), 0.5, EPS2);
}

TEST_CASE("Polyline bulge: explode arc into Arc") {
    Polyline P({Point(0,0,0), Point(1,0,0)}, {1.0});
    auto parts = P.explode();
    REQUIRE(parts.size() == 1);
    REQUIRE(parts[0]->typeName() == "Arc");
}

TEST_CASE("Polyline bulge: mixed line+arc") {
    // Three points: (0,0,0) -line-> (2,0,0) -arc(bulge=1)-> (3,0,0)
    Polyline P({Point(0,0,0), Point(2,0,0), Point(3,0,0)}, {0.0, 1.0});
    // Length = 2 (line) + pi*0.5 (semicircle of r=0.5)
    REQUIRE_NEAR(P.length(), 2.0 + M_PI * 0.5, EPS2);
    auto parts = P.explode();
    REQUIRE(parts.size() == 2);
    REQUIRE(parts[0]->typeName() == "Line");
    REQUIRE(parts[1]->typeName() == "Arc");
}

TEST_CASE("Polyline bulge: reversed flips arc direction") {
    Polyline P({Point(0,0,0), Point(1,0,0)}, {1.0});
    auto r = P.reversed();
    REQUIRE_NEAR(r->length(), P.length(), EPS2);
}

TEST_CASE("Polyline bulge: boundBox includes arc extent") {
    // Semicircle from (0,0,0) to (1,0,0) with center (0.5,0,0), r=0.5
    // Top of arc at (0.5, 0.5, 0)
    Polyline P({Point(0,0,0), Point(1,0,0)}, {1.0});
    BoundBox bb = P.boundBox();
    REQUIRE(bb.maxPt().y() > 0.0);  // arc bulges upward
}

TEST_MAIN()
