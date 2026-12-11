# GeometryCore 类图

## 总体架构

```mermaid
classDiagram
    direction TB

    %% ---- Math primitives ----
    class Vector {
        -x, y, z : double
        +x() y() z() double
        +operator+() operator-() operator*() Vector
        +dot(v) double
        +cross(v) Vector
        +magnitude() magnitudeSquared() double
        +normalized() Vector
        +normalize() Vector&
        +angle(v) double
        +isZero() isParallelTo() isPerpendicularTo() bool
        +projectOnto(v) perpendicularTo(v) Vector
    }

    class Point {
        -x, y, z : double
        +x() y() z() double
        +operator+(Vector) Point
        +operator-(Vector) Point
        +operator-(Point) Vector
        +distanceTo(pt) double
        +isEqual(pt, tol) bool
    }

    class Matrix {
        -data[4][4] : double
        +identity()$ Matrix
        +translation(tx,ty,tz)$ Matrix
        +rotationX/Y/Z(rad)$ Matrix
        +rotation(axis, rad)$ Matrix
        +scale(sx,sy,sz)$ Matrix
        +operator*(Matrix) Matrix
        +operator*(Vector) Vector
        +operator*(Point) Point
        +inverse() transpose() Matrix
        +determinant() double
        +isIdentity() bool
    }

    class Plane {
        -origin : Point
        -normal : Vector
        +distanceTo(pt) double
        +projectPoint(pt) Point
        +contains(pt, tol) bool
        +xAxis() yAxis() Vector
        +flip() flipped() void/Plane
    }

    %% ---- Abstract base ----
    class IGeometry {
        <<abstract>>
        +typeName() string
        +clone() unique_ptr~IGeometry~
    }

    class Curve {
        <<abstract>>
        +firstParam() lastParam() double
        +pointAt(t) Point
        +tangentAt(t) normalAt(t) Vector
        +length() double
        +paramAtLength(len) double
        +lengthAtParam(t) double
        +closestPoint(pt) Point
        +closestParam(pt) double
        +intersect(other) vector~Point~
        +transformed(mat) unique_ptr~Curve~
        +projected(plane) unique_ptr~Curve~
        ----
        +trim(t0,t1) unique_ptr~Curve~
        +reversed() unique_ptr~Curve~
        +offset(d, refN) unique_ptr~Curve~
        +extend(newParam) unique_ptr~Curve~
        +explode() vector~unique_ptr~Curve~~
        ----
        +split(t) pair~Curve,Curve~
        +multiSplit(params) vector~unique_ptr~Curve~~
        +discretize(nPoints) vector~Point~
        +discretize(maxDefl) vector~Point~
    }

    %% ---- Concrete curves ----
    class Line {
        +Line(start, end)
        +Line(origin, dir, len)
        +startPoint() endPoint() Point
        +direction() Vector
    }

    class Circle {
        +Circle(center, normal, radius)
        +center() Point
        +normal() Vector
        +radius() double
    }

    class Arc {
        +Arc(center, normal, r, t0, t1)
        +fromThreePoints(p1,mid,p2)$ Arc
        +startAngle() endAngle() double
    }

    class Spline {
        +throughPoints(pts, deg)$ Spline
        +Spline(poles,knots,mults,deg)
        +degree() int
        +nbPoles() int
        +pole(i) Point
    }

    class Polyline {
        +Polyline(pts)
        +nbPoints() int
        +point(i) Point
        +addPoint(pt) void
    }

    %% ---- Inheritance ----
    IGeometry <|-- Curve
    Curve <|-- Line
    Curve <|-- Circle
    Curve <|-- Arc
    Curve <|-- Spline
    Curve <|-- Polyline

    %% ---- Usage ----
    Curve ..> Point : uses
    Curve ..> Vector : uses
    Curve ..> Matrix : uses
    Curve ..> Plane : uses
    Plane ..> Point : has
    Plane ..> Vector : has
    Matrix ..> Point : transforms
    Matrix ..> Vector : transforms
    Point ..> Vector : uses
```

## Pimpl 隔离（OCC 依赖封装）

```
include/YoungCAD/          <- 公开 API，零 OCC 依赖
    Curve.h                <- 抽象接口
    Line.h  Circle.h  ...  <- 只含 struct Impl; 前向声明

source/                    <- 编译单元，OCC 只在这里出现
    OccConvert.h           <- youngcad <-> OCC 转换工具（内部）
    Line.cpp               <- struct Line::Impl { Handle(Geom_Line) }
    Circle.cpp             <- struct Circle::Impl { Handle(Geom_Circle) }
    Arc.cpp                <- struct Arc::Impl   { Handle(Geom_TrimmedCurve) }
    Spline.cpp             <- struct Spline::Impl{ Handle(Geom_BSplineCurve) }
    Polyline.cpp           <- struct Polyline::Impl{ vector<Point> + cumLen }
    Curve.cpp              <- 默认 split/multiSplit/discretize 实现
```

## Curve 接口方法分类

| 类别 | 方法 | 类型 | 说明 |
|------|------|------|------|
| **参数查询** | `firstParam/lastParam` | 纯虚 | 参数范围 |
| **点值计算** | `pointAt/tangentAt/normalAt` | 纯虚 | Frenet 标架 |
| **弧长** | `length/paramAtLength/lengthAtParam` | 纯虚 | 弧长 ↔ 参数 |
| **投影** | `closestPoint/closestParam` | 纯虚 | 最近点 |
| **相交** | `intersect` | 纯虚 | 返回交点集合 |
| **变换** | `transformed/projected` | 纯虚 | 刚体变换/平面投影 |
| **裁剪** | `trim/extend` | 纯虚 | 修改参数范围 |
| **方向** | `reversed` | 纯虚 | 翻转方向 |
| **偏移** | `offset(d, refNormal)` | 纯虚 | 平面内偏移 |
| **分解** | `explode` | 纯虚 | 拆成基元 |
| **分割** | `split/multiSplit` | 虚（有默认） | 委托 trim |
| **采样** | `discretize(int)` | 虚（有默认） | 等弧长采样 |
| **自适应采样** | `discretize(double)` | 虚（有默认） | 弦高自适应 |

## 设计决策说明

### 为什么返回 `unique_ptr<Curve>`，入参是 `const Curve&`？

```
// 入参 const&：借用读取，不转移所有权，零拷贝
auto c2 = curve1.transformed(mat);    // mat 由调用方持有

// 返回 unique_ptr：Curve 是抽象类 → 不能按值返回（切片/无法实例化）
//                  新对象由被调用方 new，调用方拿走所有权
//                  unique_ptr = 零开销 + RAII + 所有权语义清晰
```

`shared_ptr` 只在需要共享所有权时使用；这里是"你生产、我拥有"的单一所有权场景，`unique_ptr` 是正确选择。

### 为什么直接返回 `std::vector<Point>` 而不是输出参数？

```cpp
// 旧式 C 风格（有问题）：
bool intersect(const Curve& other, std::vector<Point>& out) const; // 两件事混在一起

// 现代 C++（推荐）：
std::vector<Point> intersect(const Curve& other) const;

// 调用方更自然：
for (const auto& pt : curve.intersect(other)) { ... }
auto n = curve.intersect(other).size();         // 可链式调用
```

**C++17 保证**：NRVO（Named Return Value Optimization）直接在调用方栈上构造 vector，
无拷贝开销；即使 NRVO 失效，`vector` 也通过 O(1) 移动返回。
