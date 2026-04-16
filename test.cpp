#ifndef TEST_HPP
#define TEST_HPP
#include <iostream>
#include <cstddef>

namespace core_numeric {
    class Coordenadas {
    public:
        double x, y;
        Coordenadas() : x(0), y(0) {}
        Coordenadas(double x_, double y_) : x(x_), y(y_) {}
        Coordenadas(double val) : x(val), y(val) {}
        Coordenadas operator+(const Coordenadas& o) const {
            return {x + o.x, y + o.y};
        }
        Coordenadas operator/(std::size_t n) const {
            return {x / n, y / n};
        }
        bool operator<(const Coordenadas& o) const {
            return (x*x + y*y) < (o.x*o.x + o.y*o.y);
        }
        bool operator>(const Coordenadas& o) const {
            return o < *this;
        }
        friend std::ostream& operator<<(std::ostream& os, const Coordenadas& c) {
            return os << "(" << c.x << ", " << c.y << ")";
        }
    };

    class Vector3D {
    public:
        double x, y, z;
        Vector3D() : x(0), y(0), z(0) {}
        Vector3D(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
        Vector3D(double val) : x(val), y(val), z(val) {}
        Vector3D operator+(const Vector3D& o) const {
            return {x + o.x, y + o.y, z + o.z};
        }
        Vector3D operator/(std::size_t n) const {
            return {x / n, y / n, z / n};
        }
        bool operator<(const Vector3D& o) const {
            return norm2() < o.norm2();
        }
        bool operator>(const Vector3D& o) const {
            return o < *this;
        }
        double norm2() const {
            return x*x + y*y + z*z;
        }
        friend std::ostream& operator<<(std::ostream& os, const Vector3D& v) {
            return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
        }
    };
}
#endif
