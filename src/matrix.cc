#include "matrix.hh"


std::ostream& operator<<(std::ostream& stream, const Mat3& m) {
    return stream << m.x11 << " " << m.x12 << " " << m.x13 << std::endl
                  << m.x21 << " " << m.x22 << " " << m.x23 << std::endl
                  << m.x31 << " " << m.x32 << " " << m.x33;
}