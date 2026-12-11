#include <YoungCAD/Polyline.h>
#include <YoungCAD/Line.h>
#include <YoungCAD/Arc.h>

#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <limits>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace youngcad
{

// ============================================================================
// Impl
// ============================================================================
struct Polyline::Impl
{
    static const Vector DEFAULT_NORMAL;  // (0,0,1)

    // Stored raw data
    std::vector<Point>  pts;
    std::vector<double> bulges;  // size = pts.size()-1; bulge for seg i -> i+1

    // Precomputed per-segment geometry
    struct SegGeom {
        bool   isArc;
        double len;         // arc-length of this segment

        // Arc data (only valid when isArc):
        Point  center;
        double radius;
        double theta;       // signed included angle (radians); sign(bulge) gives direction
        Vector xAxis;       // unit vector from center toward segment start
        Vector yAxis;       // xAxis rotated 90 deg in arc plane (CCW direction)
    };

    std::vector<SegGeom> segs;
    std::vector<double>  cumLen;  // cumLen[i] = arc-length from first vertex to vertex[i]

    // ------------------------------------------------------------------
    static SegGeom computeSeg(const Point& p1, const Point& p2, double b)
    {
        SegGeom s;
        const Vector chord = p2 - p1;
        const double L = chord.magnitude();

        if (std::abs(b) < 1e-10 || L < 1e-15) {
            s.isArc  = false;
            s.len    = L;
            return s;
        }

        s.isArc = true;

        // theta = 4*atan(|b|)  [signed included angle]
        const double absBulge = std::abs(b);
        const double theta_abs = 4.0 * std::atan(absBulge);
        s.theta = std::copysign(theta_abs, b);  // positive=CCW, negative=CW

        // r = L * (1 + b^2) / (4*|b|)
        s.radius = L * (1.0 + b*b) / (4.0 * absBulge);

        // Distance from chord midpoint to center:  r * cos(theta/2)
        const double d_to_center = s.radius * std::cos(theta_abs / 2.0);

        // Perpendicular CCW direction in XY plane (default normal = +Z)
        const Vector chordUnit = chord.normalized();
        // perp_CCW = DEFAULT_NORMAL x chordUnit
        const Vector perpCCW = DEFAULT_NORMAL.cross(chordUnit).normalized();

        // Center: for b>0 (CCW) center is to LEFT of chord (perpCCW direction)
        //         for b<0 (CW)  center is to RIGHT            (-perpCCW)
        const Point midChord = p1 + chord * 0.5;
        s.center = midChord + perpCCW * std::copysign(d_to_center, b);

        // Local axes: xAxis points from center to segment start.
        // yAxis = xAxis × planeNormal (not planeNormal × xAxis!) so that
        // positive angles go CCW (consistent with bulge > 0 = CCW).
        s.xAxis = (p1 - s.center).normalized();
        s.yAxis = s.xAxis.cross(DEFAULT_NORMAL).normalized();

        s.len = s.radius * theta_abs;
        return s;
    }

    void rebuild()
    {
        const int n = static_cast<int>(pts.size());
        segs.resize(static_cast<size_t>(n - 1));
        cumLen.resize(static_cast<size_t>(n), 0.0);

        for (int i = 0; i < n - 1; ++i) {
            const double b = (i < static_cast<int>(bulges.size())) ? bulges[static_cast<size_t>(i)] : 0.0;
            segs[static_cast<size_t>(i)] = computeSeg(
                pts[static_cast<size_t>(i)],
                pts[static_cast<size_t>(i+1)], b);
            cumLen[static_cast<size_t>(i+1)] =
                cumLen[static_cast<size_t>(i)] + segs[static_cast<size_t>(i)].len;
        }
    }

    double totalLen() const { return cumLen.empty() ? 0.0 : cumLen.back(); }

    // Find segment index for arc-length param t.
    int segAt(double t) const
    {
        const int n = static_cast<int>(pts.size());
        if (n < 2) return 0;
        t = std::clamp(t, 0.0, totalLen());
        auto it = std::upper_bound(cumLen.begin(), cumLen.end(), t);
        return std::clamp(static_cast<int>(it - cumLen.begin()) - 1,
                          0, n - 2);
    }

    // Evaluate position within a segment at local arc-length t_local.
    Point evalSeg(int i, double t_local) const
    {
        const SegGeom& sg = segs[static_cast<size_t>(i)];
        if (!sg.isArc) {
            const Vector dir = (pts[static_cast<size_t>(i+1)] - pts[static_cast<size_t>(i)]).normalized();
            return pts[static_cast<size_t>(i)] + dir * t_local;
        }
        // Arc: angle from xAxis = t_local / r * sign(theta)
        const double angle = (t_local / sg.radius) * (sg.theta > 0 ? 1.0 : -1.0);
        return sg.center
             + sg.xAxis * (sg.radius * std::cos(angle))
             + sg.yAxis * (sg.radius * std::sin(angle));
    }

    Vector tangentSeg(int i, double t_local) const
    {
        const SegGeom& sg = segs[static_cast<size_t>(i)];
        if (!sg.isArc) {
            return (pts[static_cast<size_t>(i+1)] - pts[static_cast<size_t>(i)]).normalized();
        }
        const double sign = (sg.theta > 0) ? 1.0 : -1.0;
        const double angle = (t_local / sg.radius) * sign;
        // tangent = sign * (-xAxis*sin + yAxis*cos)
        return (-sg.xAxis * std::sin(angle) + sg.yAxis * std::cos(angle)) * sign;
    }
};

const Vector Polyline::Impl::DEFAULT_NORMAL{0.0, 0.0, 1.0};

// ============================================================================
// Construction
// ============================================================================
Polyline::Polyline(const std::vector<Point>& pts)
    : m_impl(std::make_unique<Impl>())
{
    if (pts.size() < 2)
        throw std::invalid_argument("Polyline: need at least 2 points");
    m_impl->pts    = pts;
    m_impl->bulges.assign(pts.size() - 1, 0.0);
    m_impl->rebuild();
}

Polyline::Polyline(const std::vector<Point>& pts, const std::vector<double>& bulges)
    : m_impl(std::make_unique<Impl>())
{
    if (pts.size() < 2)
        throw std::invalid_argument("Polyline: need at least 2 points");
    if (!bulges.empty() && bulges.size() != pts.size() - 1)
        throw std::invalid_argument("Polyline: bulges.size() must equal pts.size()-1");
    m_impl->pts    = pts;
    m_impl->bulges = bulges.empty()
                   ? std::vector<double>(pts.size()-1, 0.0)
                   : bulges;
    m_impl->rebuild();
}

Polyline::~Polyline() = default;
Polyline::Polyline(const Polyline& o) : m_impl(std::make_unique<Impl>(*o.m_impl)) {}
Polyline& Polyline::operator=(const Polyline& o)
{
    if (this != &o) m_impl = std::make_unique<Impl>(*o.m_impl);
    return *this;
}
Polyline::Polyline(Polyline&&) noexcept = default;
Polyline& Polyline::operator=(Polyline&&) noexcept = default;

// ============================================================================
// Vertex access
// ============================================================================
int    Polyline::nbVertices()   const { return static_cast<int>(m_impl->pts.size()); }
Point  Polyline::vertex(int i)  const { return m_impl->pts[static_cast<size_t>(i)]; }
double Polyline::segBulge(int i) const { return m_impl->bulges[static_cast<size_t>(i)]; }
int    Polyline::nbSegments()   const { return static_cast<int>(m_impl->segs.size()); }

void Polyline::addVertex(const Point& pt, double bulge)
{
    m_impl->pts.push_back(pt);
    m_impl->bulges.push_back(bulge);
    m_impl->rebuild();
}

void Polyline::setSegBulge(int segIdx, double bulge)
{
    m_impl->bulges[static_cast<size_t>(segIdx)] = bulge;
    m_impl->rebuild();
}

// ============================================================================
// IGeometry
// ============================================================================
std::string Polyline::typeName() const { return "Polyline"; }
std::unique_ptr<IGeometry> Polyline::clone() const
{
    return std::make_unique<Polyline>(*this);
}

// ============================================================================
// Curve: parameter
// ============================================================================
double Polyline::firstParam() const { return 0.0; }
double Polyline::lastParam()  const { return m_impl->totalLen(); }

// ============================================================================
// Curve: evaluation
// ============================================================================
Point Polyline::pointAt(double param) const
{
    const int seg = m_impl->segAt(param);
    const double t_local = param - m_impl->cumLen[static_cast<size_t>(seg)];
    return m_impl->evalSeg(seg, t_local);
}

Vector Polyline::tangentAt(double param) const
{
    const int seg = m_impl->segAt(param);
    const double t_local = param - m_impl->cumLen[static_cast<size_t>(seg)];
    return m_impl->tangentSeg(seg, t_local);
}

Vector Polyline::normalAt(double param) const
{
    const Vector t = tangentAt(param);
    const Vector ref = (std::abs(t.x()) < 0.9) ? Vector(1,0,0) : Vector(0,1,0);
    return t.cross(ref).normalized();
}

// ============================================================================
// Curve: arc-length
// ============================================================================
double Polyline::length() const { return m_impl->totalLen(); }

double Polyline::paramAtLength(double len) const
{
    return std::clamp(len, 0.0, m_impl->totalLen());
}
double Polyline::lengthAtParam(double param) const
{
    return std::clamp(param, 0.0, m_impl->totalLen());
}

// ============================================================================
// Curve: projection
// ============================================================================
Point Polyline::closestPoint(const Point& pt) const
{
    double bestDist2 = std::numeric_limits<double>::max();
    Point  best;
    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const Impl::SegGeom& sg = m_impl->segs[static_cast<size_t>(i)];
        const Point& a = m_impl->pts[static_cast<size_t>(i)];
        const Point& b = m_impl->pts[static_cast<size_t>(i+1)];

        Point candidate;
        if (!sg.isArc) {
            const Vector ab = b - a;
            const double len2 = ab.magnitudeSquared();
            const double alpha = (len2 > 1e-30)
                ? std::clamp((pt - a).dot(ab) / len2, 0.0, 1.0) : 0.0;
            candidate = a + ab * alpha;
        } else {
            // Project onto arc: angle from xAxis
            const Vector fromCenter = (pt - sg.center);
            const double cx = fromCenter.dot(sg.xAxis);
            const double cy = fromCenter.dot(sg.yAxis);
            double angle = std::atan2(cy, cx);
            const double thetaEnd = sg.theta;
            if (thetaEnd > 0 && angle < 0) angle += 2.0*M_PI;
            if (thetaEnd < 0 && angle > 0) angle -= 2.0*M_PI;
            angle = std::clamp(angle, std::min(0.0, thetaEnd), std::max(0.0, thetaEnd));
            candidate = sg.center + sg.xAxis*(sg.radius*std::cos(angle))
                                  + sg.yAxis*(sg.radius*std::sin(angle));
        }
        const double d2 = pt.distanceTo(candidate) * pt.distanceTo(candidate);
        if (d2 < bestDist2) { bestDist2 = d2; best = candidate; }
    }
    return best;
}

double Polyline::closestParam(const Point& pt) const
{
    double bestDist2 = std::numeric_limits<double>::max();
    double bestParam = 0.0;
    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const Impl::SegGeom& sg = m_impl->segs[static_cast<size_t>(i)];
        const Point& a = m_impl->pts[static_cast<size_t>(i)];
        const Point& b = m_impl->pts[static_cast<size_t>(i+1)];
        double localParam = 0.0;
        Point candidate;

        if (!sg.isArc) {
            const Vector ab = b - a;
            const double len2 = ab.magnitudeSquared();
            const double alpha = (len2 > 1e-30)
                ? std::clamp((pt - a).dot(ab) / len2, 0.0, 1.0) : 0.0;
            candidate = a + ab * alpha;
            localParam = alpha * sg.len;
        } else {
            const Vector fromCenter = (pt - sg.center);
            const double cx = fromCenter.dot(sg.xAxis);
            const double cy = fromCenter.dot(sg.yAxis);
            double angle = std::atan2(cy, cx);
            const double thetaEnd = sg.theta;
            if (thetaEnd > 0 && angle < 0) angle += 2.0*M_PI;
            if (thetaEnd < 0 && angle > 0) angle -= 2.0*M_PI;
            angle = std::clamp(angle, std::min(0.0,thetaEnd), std::max(0.0,thetaEnd));
            candidate = sg.center + sg.xAxis*(sg.radius*std::cos(angle))
                                  + sg.yAxis*(sg.radius*std::sin(angle));
            localParam = sg.radius * std::abs(angle);
        }

        const double d2 = pt.distanceTo(candidate) * pt.distanceTo(candidate);
        if (d2 < bestDist2) {
            bestDist2  = d2;
            bestParam  = m_impl->cumLen[static_cast<size_t>(i)] + localParam;
        }
    }
    return bestParam;
}

std::vector<Point> Polyline::intersect(const Curve& /*other*/) const { return {}; }

// ============================================================================
// Curve: transformations
// ============================================================================
std::unique_ptr<Curve> Polyline::transformed(const Matrix& mat) const
{
    std::vector<Point> newPts;
    newPts.reserve(static_cast<size_t>(nbVertices()));
    for (const auto& p : m_impl->pts) newPts.push_back(mat * p);
    return std::make_unique<Polyline>(newPts, m_impl->bulges);
}

std::unique_ptr<Curve> Polyline::projected(const Plane& plane) const
{
    std::vector<Point> newPts;
    newPts.reserve(static_cast<size_t>(nbVertices()));
    for (const auto& p : m_impl->pts) newPts.push_back(plane.projectPoint(p));
    return std::make_unique<Polyline>(newPts, m_impl->bulges);
}

BoundBox Polyline::boundBox() const
{
    BoundBox box;
    for (const auto& p : m_impl->pts) box.expand(p);
    // Also sample arc midpoints so the box covers the arc bulge
    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const Impl::SegGeom& sg = m_impl->segs[static_cast<size_t>(i)];
        if (sg.isArc) {
            const double midAngle = sg.theta * 0.5;
            const Point midPt = sg.center
                + sg.xAxis * (sg.radius * std::cos(midAngle))
                + sg.yAxis * (sg.radius * std::sin(midAngle));
            box.expand(midPt);
        }
    }
    return box;
}

// ============================================================================
// Advanced editing
// ============================================================================
std::unique_ptr<Curve> Polyline::trim(double t0, double t1) const
{
    std::vector<Point>  newPts;
    std::vector<double> newBulges;

    newPts.push_back(pointAt(t0));

    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const double segStart = m_impl->cumLen[static_cast<size_t>(i)];
        const double segEnd   = m_impl->cumLen[static_cast<size_t>(i+1)];
        // Skip segments entirely outside [t0,t1]
        if (segEnd <= t0 || segStart >= t1) continue;
        // Add end vertex if it falls within range
        if (segEnd < t1) {
            newPts.push_back(m_impl->pts[static_cast<size_t>(i+1)]);
            newBulges.push_back(m_impl->segs[static_cast<size_t>(i)].isArc ? m_impl->bulges[static_cast<size_t>(i)] : 0.0);
        }
    }
    newPts.push_back(pointAt(t1));
    newBulges.push_back(0.0);  // last segment bulge placeholder
    newBulges.resize(newPts.size()-1, 0.0);

    if (newPts.size() < 2) {
        newPts = { pointAt(t0), pointAt(t1) };
        newBulges = {0.0};
    }
    return std::make_unique<Polyline>(newPts, newBulges);
}

std::unique_ptr<Curve> Polyline::reversed() const
{
    std::vector<Point>  rev(m_impl->pts.rbegin(), m_impl->pts.rend());
    std::vector<double> revB(m_impl->bulges.rbegin(), m_impl->bulges.rend());
    for (auto& b : revB) b = -b;  // flip CCW/CW
    return std::make_unique<Polyline>(rev, revB);
}

std::unique_ptr<Curve> Polyline::offset(double distance, const Vector& refNormal) const
{
    std::vector<Point> newPts;
    newPts.reserve(m_impl->pts.size());
    const int n = static_cast<int>(m_impl->pts.size());
    for (int i = 0; i < n; ++i) {
        Vector tan;
        if (i > 0)
            tan += (m_impl->pts[static_cast<size_t>(i)] - m_impl->pts[static_cast<size_t>(i-1)]).normalized();
        if (i < n-1)
            tan += (m_impl->pts[static_cast<size_t>(i+1)] - m_impl->pts[static_cast<size_t>(i)]).normalized();
        if (tan.isZero()) tan = Vector(1,0,0);
        newPts.push_back(m_impl->pts[static_cast<size_t>(i)] + refNormal.cross(tan).normalized() * distance);
    }
    return std::make_unique<Polyline>(newPts, m_impl->bulges);
}

std::unique_ptr<Curve> Polyline::extend(double newParam) const
{
    if (newParam < firstParam()) {
        std::vector<Point> newPts;
        newPts.push_back(pointAt(newParam));
        newPts.insert(newPts.end(), m_impl->pts.begin(), m_impl->pts.end());
        std::vector<double> newB = {0.0};
        newB.insert(newB.end(), m_impl->bulges.begin(), m_impl->bulges.end());
        return std::make_unique<Polyline>(newPts, newB);
    }
    std::vector<Point> newPts = m_impl->pts;
    newPts.push_back(pointAt(newParam));
    std::vector<double> newB = m_impl->bulges;
    newB.push_back(0.0);
    return std::make_unique<Polyline>(newPts, newB);
}

std::vector<std::unique_ptr<Curve>> Polyline::explode() const
{
    std::vector<std::unique_ptr<Curve>> result;
    result.reserve(m_impl->segs.size());
    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const Impl::SegGeom& sg = m_impl->segs[static_cast<size_t>(i)];
        const Point& a = m_impl->pts[static_cast<size_t>(i)];
        const Point& b = m_impl->pts[static_cast<size_t>(i+1)];
        if (!sg.isArc) {
            result.push_back(std::make_unique<Line>(a, b));
        } else {
            // Reconstruct Arc from segment geometry
            const Vector normal = Impl::DEFAULT_NORMAL * (sg.theta > 0 ? 1.0 : -1.0);
            result.push_back(std::make_unique<Arc>(
                sg.center, normal, sg.radius, 0.0, sg.theta));
        }
    }
    return result;
}

std::vector<Point> Polyline::discretize(int nPoints) const
{
    if (nPoints < 2) nPoints = 2;
    std::vector<Point> result;
    result.reserve(static_cast<size_t>(nPoints));
    const double step = length() / (nPoints - 1);
    for (int i = 0; i < nPoints; ++i)
        result.push_back(pointAt(std::min(i * step, length())));
    return result;
}

std::vector<Point> Polyline::discretize(double maxDeflection) const
{
    // All vertices + arc midpoints where needed
    std::vector<Point> result;
    result.push_back(m_impl->pts[0]);
    for (int i = 0; i < static_cast<int>(m_impl->segs.size()); ++i) {
        const Impl::SegGeom& sg = m_impl->segs[static_cast<size_t>(i)];
        if (sg.isArc) {
            // Estimate chord height: h = r * (1 - cos(theta/2))
            const double h = sg.radius * (1.0 - std::cos(std::abs(sg.theta) / 2.0));
            if (h > maxDeflection) {
                // Subdivide: add midpoint
                const double midAngle = sg.theta * 0.5;
                result.push_back(sg.center
                    + sg.xAxis * (sg.radius * std::cos(midAngle))
                    + sg.yAxis * (sg.radius * std::sin(midAngle)));
            }
        }
        result.push_back(m_impl->pts[static_cast<size_t>(i+1)]);
    }
    return result;
}

} // namespace youngcad
