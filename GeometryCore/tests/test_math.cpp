// test_math.cpp -- unit tests for Vector, Point, Matrix, Plane, BoundBox

#include "TestRunner.h"

#include <YoungCAD/Vector.h>
#include <YoungCAD/Point.h>
#include <YoungCAD/Matrix.h>
#include <YoungCAD/Plane.h>
#include <YoungCAD/BoundBox.h>

#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
using namespace youngcad;

static const double EPS = 1e-9;

// ============================================================
// Vector
// ============================================================
TEST_CASE("Vector: construction and accessors") {
    Vector v(1,2,3);
    REQUIRE_NEAR(v.x(), 1.0, EPS);
    REQUIRE_NEAR(v.y(), 2.0, EPS);
    REQUIRE_NEAR(v.z(), 3.0, EPS);

    Vector v0;
    REQUIRE(v0.isZero());
}

TEST_CASE("Vector: arithmetic operators") {
    Vector a(1,0,0), b(0,1,0);
    Vector sum = a + b;
    REQUIRE_NEAR(sum.x(), 1.0, EPS);
    REQUIRE_NEAR(sum.y(), 1.0, EPS);

    Vector diff = a - b;
    REQUIRE_NEAR(diff.x(), 1.0, EPS);
    REQUIRE_NEAR(diff.y(), -1.0, EPS);

    Vector scaled = a * 3.0;
    REQUIRE_NEAR(scaled.x(), 3.0, EPS);

    Vector scaled2 = 3.0 * a;  // friend operator
    REQUIRE_NEAR(scaled2.x(), 3.0, EPS);

    Vector divided = b / 2.0;
    REQUIRE_NEAR(divided.y(), 0.5, EPS);

    Vector neg = -a;
    REQUIRE_NEAR(neg.x(), -1.0, EPS);
}

TEST_CASE("Vector: compound assignment") {
    Vector v(1,2,3);
    v += Vector(1,0,0);
    REQUIRE_NEAR(v.x(), 2.0, EPS);
    v -= Vector(0,1,0);
    REQUIRE_NEAR(v.y(), 1.0, EPS);
    v *= 2.0;
    REQUIRE_NEAR(v.x(), 4.0, EPS);
    v /= 2.0;
    REQUIRE_NEAR(v.x(), 2.0, EPS);
}

TEST_CASE("Vector: dot and cross products") {
    Vector x(1,0,0), y(0,1,0), z(0,0,1);
    REQUIRE_NEAR(x.dot(y), 0.0, EPS);
    REQUIRE_NEAR(x.dot(x), 1.0, EPS);

    Vector c = x.cross(y);
    REQUIRE_NEAR(c.x(), 0.0, EPS);
    REQUIRE_NEAR(c.y(), 0.0, EPS);
    REQUIRE_NEAR(c.z(), 1.0, EPS);

    Vector c2 = y.cross(x);  // opposite sign
    REQUIRE_NEAR(c2.z(), -1.0, EPS);
}

TEST_CASE("Vector: magnitude and normalization") {
    Vector v(3,4,0);
    REQUIRE_NEAR(v.magnitude(), 5.0, EPS);
    REQUIRE_NEAR(v.magnitudeSquared(), 25.0, EPS);

    Vector n = v.normalized();
    REQUIRE_NEAR(n.magnitude(), 1.0, EPS);
    REQUIRE_NEAR(n.x(), 0.6, EPS);

    Vector zero;
    REQUIRE(zero.normalized().isZero());

    v.normalize();
    REQUIRE_NEAR(v.magnitude(), 1.0, EPS);
}

TEST_CASE("Vector: angle") {
    Vector x(1,0,0), y(0,1,0);
    REQUIRE_NEAR(x.angle(y), M_PI/2.0, 1e-9);
    REQUIRE_NEAR(x.angle(x), 0.0, 1e-9);
    REQUIRE_NEAR(x.angle(-x), M_PI, 1e-9);
}

TEST_CASE("Vector: classification") {
    Vector x(1,0,0), y(0,1,0);
    REQUIRE(x.isParallelTo(x * 2));
    REQUIRE(!x.isParallelTo(y));
    REQUIRE(x.isPerpendicularTo(y));
    REQUIRE(!x.isPerpendicularTo(x));
}

TEST_CASE("Vector: projection") {
    Vector a(3,4,0), onto(1,0,0);
    REQUIRE_NEAR(a.projectionLength(onto), 3.0, EPS);

    Vector proj = a.projectOnto(onto);
    REQUIRE_NEAR(proj.x(), 3.0, EPS);
    REQUIRE_NEAR(proj.y(), 0.0, EPS);

    Vector perp = a.perpendicularTo(onto);
    REQUIRE_NEAR(perp.x(), 0.0, EPS);
    REQUIRE_NEAR(perp.y(), 4.0, EPS);
}

TEST_CASE("Vector: equality") {
    REQUIRE(Vector(1,2,3) == Vector(1,2,3));
    REQUIRE(Vector(1,2,3) != Vector(1,2,4));
}

// ============================================================
// Point
// ============================================================
TEST_CASE("Point: construction") {
    Point p(1,2,3);
    REQUIRE_NEAR(p.x(), 1.0, EPS);
    REQUIRE_NEAR(p.y(), 2.0, EPS);
    REQUIRE_NEAR(p.z(), 3.0, EPS);

    Point p0;
    REQUIRE(p0 == Point(0,0,0));
}

TEST_CASE("Point: distance and equality") {
    Point a(0,0,0), b(3,4,0);
    REQUIRE_NEAR(a.distanceTo(b), 5.0, EPS);
    REQUIRE(a.isEqual(Point(0,0,1e-7)));
    REQUIRE(!a.isEqual(b));
}

TEST_CASE("Point: arithmetic with vector") {
    Point p(1,2,3);
    Vector v(1,0,0);
    Point p2 = p + v;
    REQUIRE_NEAR(p2.x(), 2.0, EPS);

    Point p3 = p - v;
    REQUIRE_NEAR(p3.x(), 0.0, EPS);

    // Point - Point = Vector
    Vector d = p2 - p;
    REQUIRE_NEAR(d.x(), 1.0, EPS);
}

TEST_CASE("Point: compound assignment") {
    Point p(1,1,1);
    p += Vector(1,0,0);
    REQUIRE_NEAR(p.x(), 2.0, EPS);
    p -= Vector(0,1,0);
    REQUIRE_NEAR(p.y(), 0.0, EPS);
}

// ============================================================
// Matrix
// ============================================================
TEST_CASE("Matrix: identity") {
    Matrix m = Matrix::identity();
    REQUIRE(m.isIdentity());
    Point p(1,2,3);
    Point tp = m * p;
    REQUIRE_NEAR(tp.x(), 1.0, EPS);
    REQUIRE_NEAR(tp.y(), 2.0, EPS);
    REQUIRE_NEAR(tp.z(), 3.0, EPS);
}

TEST_CASE("Matrix: translation") {
    Matrix t = Matrix::translation(1,2,3);
    Point p(0,0,0);
    Point tp = t * p;
    REQUIRE_NEAR(tp.x(), 1.0, EPS);
    REQUIRE_NEAR(tp.y(), 2.0, EPS);
    REQUIRE_NEAR(tp.z(), 3.0, EPS);

    // Vector should NOT be translated (w=0)
    Vector v(1,0,0);
    Vector tv = t * v;
    REQUIRE_NEAR(tv.x(), 1.0, EPS);
    REQUIRE_NEAR(tv.y(), 0.0, EPS);
}

TEST_CASE("Matrix: rotation Z 90 degrees") {
    Matrix r = Matrix::rotationZ(M_PI / 2.0);
    Point p(1,0,0);
    Point rp = r * p;
    REQUIRE_NEAR(rp.x(), 0.0, 1e-9);
    REQUIRE_NEAR(rp.y(), 1.0, 1e-9);
    REQUIRE_NEAR(rp.z(), 0.0, 1e-9);
}

TEST_CASE("Matrix: rotation X 90 degrees") {
    Matrix r = Matrix::rotationX(M_PI / 2.0);
    Point p(0,1,0);
    Point rp = r * p;
    REQUIRE_NEAR(rp.x(), 0.0, 1e-9);
    REQUIRE_NEAR(rp.y(), 0.0, 1e-9);
    REQUIRE_NEAR(rp.z(), 1.0, 1e-9);
}

TEST_CASE("Matrix: arbitrary axis rotation") {
    // 180 deg around Z
    Matrix r = Matrix::rotation(Vector(0,0,1), M_PI);
    Point p(1,0,0);
    Point rp = r * p;
    REQUIRE_NEAR(rp.x(), -1.0, 1e-9);
    REQUIRE_NEAR(rp.y(),  0.0, 1e-9);
}

TEST_CASE("Matrix: scale") {
    Matrix s = Matrix::scale(2,3,4);
    Point p(1,1,1);
    Point sp = s * p;
    REQUIRE_NEAR(sp.x(), 2.0, EPS);
    REQUIRE_NEAR(sp.y(), 3.0, EPS);
    REQUIRE_NEAR(sp.z(), 4.0, EPS);
}

TEST_CASE("Matrix: multiply chain") {
    Matrix t = Matrix::translation(1,0,0);
    Matrix r = Matrix::rotationZ(M_PI/2.0);
    // Translate then rotate
    Matrix tr = r * t;
    Point p(0,0,0);
    Point rp = tr * p;
    REQUIRE_NEAR(rp.x(), 0.0, 1e-9);
    REQUIRE_NEAR(rp.y(), 1.0, 1e-9);
}

TEST_CASE("Matrix: inverse") {
    Matrix t = Matrix::translation(3,4,5);
    Matrix inv = t.inverse();
    Matrix prod = t * inv;
    REQUIRE(prod.isIdentity(1e-9));
}

TEST_CASE("Matrix: transpose") {
    Matrix r = Matrix::rotationZ(0.3);
    Matrix rt = r.transpose();
    Matrix rrt = r * rt;
    REQUIRE(rrt.isIdentity(1e-9));
}

TEST_CASE("Matrix: determinant of identity is 1") {
    REQUIRE_NEAR(Matrix::identity().determinant(), 1.0, EPS);
}

// ============================================================
// Plane
// ============================================================
TEST_CASE("Plane: distance to point") {
    Plane xz(Point(0,0,0), Vector(0,1,0));  // XZ plane, normal = +Y
    REQUIRE_NEAR(xz.distanceTo(Point(0,1,0)),  1.0, EPS);
    REQUIRE_NEAR(xz.distanceTo(Point(0,-2,0)), -2.0, EPS);
    REQUIRE_NEAR(xz.distanceTo(Point(5,0,3)),   0.0, EPS);
}

TEST_CASE("Plane: project point") {
    Plane xz(Point(0,0,0), Vector(0,1,0));
    Point proj = xz.projectPoint(Point(3,5,7));
    REQUIRE_NEAR(proj.x(), 3.0, EPS);
    REQUIRE_NEAR(proj.y(), 0.0, EPS);
    REQUIRE_NEAR(proj.z(), 7.0, EPS);
}

TEST_CASE("Plane: contains") {
    Plane xy(Point(0,0,0), Vector(0,0,1));
    REQUIRE(xy.contains(Point(1,2,0)));
    REQUIRE(!xy.contains(Point(1,2,0.1)));
}

TEST_CASE("Plane: local axes form right-hand frame") {
    Plane pl(Point(0,0,0), Vector(0,0,1));
    Vector x = pl.xAxis();
    Vector y = pl.yAxis();
    Vector n = pl.normal();
    // x and y should be in the plane
    REQUIRE_NEAR(x.dot(n), 0.0, EPS);
    REQUIRE_NEAR(y.dot(n), 0.0, EPS);
    // x cross y should be parallel to normal
    Vector cross = x.cross(y);
    REQUIRE_NEAR(cross.dot(n.normalized()), 1.0, 1e-9);
}

TEST_CASE("Plane: flip") {
    Plane pl(Point(0,0,0), Vector(0,0,1));
    REQUIRE_NEAR(pl.distanceTo(Point(0,0,1)), 1.0, EPS);
    pl.flip();
    REQUIRE_NEAR(pl.distanceTo(Point(0,0,1)), -1.0, EPS);
}

// ============================================================
// BoundBox
// ============================================================
TEST_CASE("BoundBox: empty is invalid") {
    BoundBox b;
    REQUIRE(!b.isValid());
}

TEST_CASE("BoundBox: construction from min/max") {
    BoundBox b(Point(0,0,0), Point(1,2,3));
    REQUIRE(b.isValid());
    REQUIRE_NEAR(b.sizeX(), 1.0, EPS);
    REQUIRE_NEAR(b.sizeY(), 2.0, EPS);
    REQUIRE_NEAR(b.sizeZ(), 3.0, EPS);
}

TEST_CASE("BoundBox: center") {
    BoundBox b(Point(0,0,0), Point(2,4,6));
    Point c = b.center();
    REQUIRE_NEAR(c.x(), 1.0, EPS);
    REQUIRE_NEAR(c.y(), 2.0, EPS);
    REQUIRE_NEAR(c.z(), 3.0, EPS);
}

TEST_CASE("BoundBox: expand with points") {
    BoundBox b;
    b.expand(Point(1,2,3));
    b.expand(Point(-1,0,5));
    REQUIRE_NEAR(b.minPt().x(), -1.0, EPS);
    REQUIRE_NEAR(b.maxPt().z(),  5.0, EPS);
}

TEST_CASE("BoundBox: contains") {
    BoundBox b(Point(0,0,0), Point(1,1,1));
    REQUIRE(b.contains(Point(0.5,0.5,0.5)));
    REQUIRE(b.contains(Point(0,0,0)));
    REQUIRE(!b.contains(Point(1.1,0.5,0.5)));
}

TEST_CASE("BoundBox: overlaps") {
    BoundBox a(Point(0,0,0), Point(2,2,2));
    BoundBox b(Point(1,1,1), Point(3,3,3));
    BoundBox c(Point(3,3,3), Point(4,4,4));
    REQUIRE(a.overlaps(b));
    REQUIRE(!a.overlaps(c));
}

TEST_CASE("BoundBox: merged") {
    BoundBox a(Point(0,0,0), Point(1,1,1));
    BoundBox b(Point(2,2,2), Point(3,3,3));
    BoundBox m = a.merged(b);
    REQUIRE_NEAR(m.minPt().x(), 0.0, EPS);
    REQUIRE_NEAR(m.maxPt().x(), 3.0, EPS);
}

TEST_MAIN()
