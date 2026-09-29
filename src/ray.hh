#ifndef RAY_HH
#define RAY_HH

#include "vector.hh"

struct Ray {
    Vec3 origin, direction;

    Vec3 at(double t) const {
        return origin + direction * t;
    }
};


#endif /* RAY_HH */