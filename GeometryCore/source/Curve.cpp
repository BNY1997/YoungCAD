#include <YoungCAD/Curve.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace youngcad
{

// ── split ─────────────────────────────────────────────────────────────────
std::pair<std::unique_ptr<Curve>, std::unique_ptr<Curve>>
Curve::split(double t) const
{
    return { trim(firstParam(), t), trim(t, lastParam()) };
}

// ── multiSplit ────────────────────────────────────────────────────────────
std::vector<std::unique_ptr<Curve>>
Curve::multiSplit(std::vector<double> params) const
{
    std::sort(params.begin(), params.end());
    params.erase(std::unique(params.begin(), params.end()), params.end());

    std::vector<std::unique_ptr<Curve>> result;
    double t0 = firstParam();
    for (double t : params) {
        if (t <= t0 || t >= lastParam()) continue;
        result.push_back(trim(t0, t));
        t0 = t;
    }
    result.push_back(trim(t0, lastParam()));
    return result;
}

// ── discretize(int) ───────────────────────────────────────────────────────
std::vector<Point> Curve::discretize(int nPoints) const
{
    if (nPoints < 2) nPoints = 2;
    std::vector<Point> result;
    result.reserve(static_cast<size_t>(nPoints));
    const double totalLen = length();
    const double step = totalLen / (nPoints - 1);
    for (int i = 0; i < nPoints; ++i) {
        const double len = std::min(i * step, totalLen);
        result.push_back(pointAt(paramAtLength(len)));
    }
    return result;
}

// ── discretize(double) -- adaptive chord-height subdivision ───────────────
std::vector<Point> Curve::discretize(double maxDeflection) const
{
    if (maxDeflection <= 0.0)
        throw std::invalid_argument("Curve::discretize: maxDeflection must be > 0");

    std::vector<Point> result;
    result.push_back(pointAt(firstParam()));

    // Recursive lambda: subdivide [t0,t1] until chord-height <= maxDeflection.
    struct Sub {
        const Curve& c;
        double maxDefl;
        void operator()(double t0, double t1,
                        const Point& p0, const Point& p1,
                        std::vector<Point>& out, int depth) const
        {
            const double tm = (t0 + t1) * 0.5;
            const Point  pm = c.pointAt(tm);

            // Chord-height: perpendicular distance from pm to segment p0->p1.
            const Vector chord = p1 - p0;
            const double len2  = chord.magnitudeSquared();
            double h = 0.0;
            if (len2 > 1e-30) {
                const Vector d     = pm - p0;
                const double alpha = std::clamp(d.dot(chord) / len2, 0.0, 1.0);
                h = pm.distanceTo(p0 + chord * alpha);
            }

            if (h > maxDefl && depth < 20) {
                (*this)(t0, tm, p0, pm, out, depth + 1);
                (*this)(tm, t1, pm, p1, out, depth + 1);
            } else {
                out.push_back(p1);
            }
        }
    };

    Sub{*this, maxDeflection}(
        firstParam(), lastParam(),
        result.front(), pointAt(lastParam()),
        result, 0);
    return result;
}

} // namespace youngcad
