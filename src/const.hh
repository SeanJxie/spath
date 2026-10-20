#ifndef CONST_HH
#define CONST_HH

constexpr double PI = 3.14159265358979323846;
constexpr double INV_PI = 1.0 / PI;
constexpr double RAY_OFFSET = 1e-6;
constexpr double EPSILON = 1e-12;
constexpr double DEGREE_TO_RADIAN = PI / 180.0;

constexpr double INTERSECT_MIN_T = EPSILON;
constexpr double INTERSECT_MAX_T = 1e4;

#endif /* CONST_HH */