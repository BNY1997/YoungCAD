#pragma once

#include <cmath>
#include "Vector.h"
#include "Point.h"

namespace youngcad
{
    // Row-major 4×4 transformation matrix for 3-D affine transforms.
    class Matrix
    {
    public:
        // ── Construction ──────────────────────────────────────────────────────
        Matrix() noexcept { setIdentity(); }

        Matrix(double m00, double m01, double m02, double m03,
               double m10, double m11, double m12, double m13,
               double m20, double m21, double m22, double m23,
               double m30, double m31, double m32, double m33) noexcept
        {
            data_[0][0]=m00; data_[0][1]=m01; data_[0][2]=m02; data_[0][3]=m03;
            data_[1][0]=m10; data_[1][1]=m11; data_[1][2]=m12; data_[1][3]=m13;
            data_[2][0]=m20; data_[2][1]=m21; data_[2][2]=m22; data_[2][3]=m23;
            data_[3][0]=m30; data_[3][1]=m31; data_[3][2]=m32; data_[3][3]=m33;
        }

        // ── Static factories ──────────────────────────────────────────────────
        static Matrix identity() noexcept { return Matrix(); }

        static Matrix translation(double tx, double ty, double tz) noexcept
        {
            Matrix m;
            m.data_[0][3] = tx; m.data_[1][3] = ty; m.data_[2][3] = tz;
            return m;
        }
        static Matrix translation(const Vector& t) noexcept
        {
            return translation(t.x(), t.y(), t.z());
        }

        static Matrix scale(double sx, double sy, double sz) noexcept
        {
            Matrix m;
            m.data_[0][0] = sx; m.data_[1][1] = sy; m.data_[2][2] = sz;
            return m;
        }
        static Matrix uniformScale(double s) noexcept { return scale(s, s, s); }

        static Matrix rotationX(double rad) noexcept
        {
            const double c = std::cos(rad), s = std::sin(rad);
            return Matrix(1, 0,  0, 0,
                          0, c, -s, 0,
                          0, s,  c, 0,
                          0, 0,  0, 1);
        }
        static Matrix rotationY(double rad) noexcept
        {
            const double c = std::cos(rad), s = std::sin(rad);
            return Matrix( c, 0, s, 0,
                           0, 1, 0, 0,
                          -s, 0, c, 0,
                           0, 0, 0, 1);
        }
        static Matrix rotationZ(double rad) noexcept
        {
            const double c = std::cos(rad), s = std::sin(rad);
            return Matrix(c, -s, 0, 0,
                          s,  c, 0, 0,
                          0,  0, 1, 0,
                          0,  0, 0, 1);
        }
        /// Rotation around an arbitrary axis (Rodrigues' formula).
        static Matrix rotation(const Vector& axis, double rad) noexcept
        {
            const Vector k = axis.normalized();
            const double c = std::cos(rad), s = std::sin(rad), t = 1.0 - c;
            const double x = k.x(), y = k.y(), z = k.z();
            return Matrix(t*x*x+c,   t*x*y-s*z, t*x*z+s*y, 0,
                          t*x*y+s*z, t*y*y+c,   t*y*z-s*x, 0,
                          t*x*z-s*y, t*y*z+s*x, t*z*z+c,   0,
                          0,         0,          0,          1);
        }

        // ── Element access ────────────────────────────────────────────────────
        double element(int row, int col) const noexcept { return data_[row][col]; }
        void setElement(int row, int col, double v) noexcept { data_[row][col] = v; }

        // ── Arithmetic ────────────────────────────────────────────────────────
        Matrix operator+(const Matrix& rhs) const noexcept
        {
            Matrix r; r.setZero();
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    r.data_[i][j] = data_[i][j] + rhs.data_[i][j];
            return r;
        }
        Matrix operator-(const Matrix& rhs) const noexcept
        {
            Matrix r; r.setZero();
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    r.data_[i][j] = data_[i][j] - rhs.data_[i][j];
            return r;
        }
        Matrix operator*(const Matrix& rhs) const noexcept
        {
            Matrix r; r.setZero();
            for (int i = 0; i < 4; ++i)
                for (int k = 0; k < 4; ++k)
                    for (int j = 0; j < 4; ++j)
                        r.data_[i][j] += data_[i][k] * rhs.data_[k][j];
            return r;
        }

        // ── Transform direction (w = 0) ───────────────────────────────────────
        Vector operator*(const Vector& v) const noexcept
        {
            const double x = v.x(), y = v.y(), z = v.z();
            return Vector(data_[0][0]*x + data_[0][1]*y + data_[0][2]*z,
                          data_[1][0]*x + data_[1][1]*y + data_[1][2]*z,
                          data_[2][0]*x + data_[2][1]*y + data_[2][2]*z);
        }
        // ── Transform position (w = 1) ────────────────────────────────────────
        Point operator*(const Point& p) const noexcept
        {
            const double x = p.x(), y = p.y(), z = p.z();
            const double rx = data_[0][0]*x + data_[0][1]*y + data_[0][2]*z + data_[0][3];
            const double ry = data_[1][0]*x + data_[1][1]*y + data_[1][2]*z + data_[1][3];
            const double rz = data_[2][0]*x + data_[2][1]*y + data_[2][2]*z + data_[2][3];
            const double rw = data_[3][0]*x + data_[3][1]*y + data_[3][2]*z + data_[3][3];
            if (std::abs(rw - 1.0) < 1e-12) return Point(rx, ry, rz);
            return Point(rx/rw, ry/rw, rz/rw);
        }

        // ── Transpose & inverse ───────────────────────────────────────────────
        Matrix transpose() const noexcept
        {
            Matrix r; r.setZero();
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    r.data_[i][j] = data_[j][i];
            return r;
        }

        double determinant() const noexcept
        {
            auto d3 = [](double a, double b, double c,
                         double d, double e, double f,
                         double g, double h, double k) noexcept {
                return a*(e*k-f*h) - b*(d*k-f*g) + c*(d*h-e*g);
            };
#define M(r,c) data_[r][c]
            return  M(0,0)*d3(M(1,1),M(1,2),M(1,3), M(2,1),M(2,2),M(2,3), M(3,1),M(3,2),M(3,3))
                   -M(0,1)*d3(M(1,0),M(1,2),M(1,3), M(2,0),M(2,2),M(2,3), M(3,0),M(3,2),M(3,3))
                   +M(0,2)*d3(M(1,0),M(1,1),M(1,3), M(2,0),M(2,1),M(2,3), M(3,0),M(3,1),M(3,3))
                   -M(0,3)*d3(M(1,0),M(1,1),M(1,2), M(2,0),M(2,1),M(2,2), M(3,0),M(3,1),M(3,2));
#undef M
        }

        /// Gauss-Jordan inverse. Returns identity if matrix is singular.
        Matrix inverse() const noexcept
        {
            double a[4][8];
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) a[i][j] = data_[i][j];
                for (int j = 0; j < 4; ++j) a[i][j+4] = (i == j) ? 1.0 : 0.0;
            }
            for (int col = 0; col < 4; ++col) {
                int pivot = col;
                for (int r = col+1; r < 4; ++r)
                    if (std::abs(a[r][col]) > std::abs(a[pivot][col])) pivot = r;
                for (int j = 0; j < 8; ++j) std::swap(a[col][j], a[pivot][j]);
                const double pv = a[col][col];
                if (std::abs(pv) < 1e-15) return identity();
                for (int j = 0; j < 8; ++j) a[col][j] /= pv;
                for (int r = 0; r < 4; ++r) {
                    if (r == col) continue;
                    const double f = a[r][col];
                    for (int j = 0; j < 8; ++j) a[r][j] -= f * a[col][j];
                }
            }
            Matrix r; r.setZero();
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    r.data_[i][j] = a[i][j+4];
            return r;
        }

        // ── Utilities ─────────────────────────────────────────────────────────
        void setIdentity() noexcept
        {
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    data_[i][j] = (i == j) ? 1.0 : 0.0;
        }
        void setZero() noexcept
        {
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    data_[i][j] = 0.0;
        }
        bool isIdentity(double tol = 1e-10) const noexcept
        {
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    if (std::abs(data_[i][j] - (i==j ? 1.0 : 0.0)) > tol) return false;
            return true;
        }
        bool operator==(const Matrix& rhs) const noexcept
        {
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    if (std::abs(data_[i][j] - rhs.data_[i][j]) > 1e-10) return false;
            return true;
        }
        bool operator!=(const Matrix& rhs) const noexcept { return !(*this == rhs); }

    private:
        double data_[4][4];
    };
}