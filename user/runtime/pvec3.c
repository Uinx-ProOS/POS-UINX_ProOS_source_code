#include "runtime/pvec3.h"

pvec3_t pvec3_add(pvec3_t a, pvec3_t b) { pvec3_t r = {a.x+b.x, a.y+b.y, a.z+b.z}; return r; }
pvec3_t pvec3_sub(pvec3_t a, pvec3_t b) { pvec3_t r = {a.x-b.x, a.y-b.y, a.z-b.z}; return r; }
pvec3_t pvec3_scale(pvec3_t a, double s) { pvec3_t r = {a.x*s, a.y*s, a.z*s}; return r; }
double  pvec3_dot(pvec3_t a, pvec3_t b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
pvec3_t pvec3_cross(pvec3_t a, pvec3_t b) {
    pvec3_t r = { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x };
    return r;
}
