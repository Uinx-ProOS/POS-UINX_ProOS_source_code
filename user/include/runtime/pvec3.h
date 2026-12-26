#ifndef PROOS_RT_PVEC3_H
#define PROOS_RT_PVEC3_H

typedef struct { double x, y, z; } pvec3_t;

pvec3_t pvec3_add(pvec3_t a, pvec3_t b);
pvec3_t pvec3_sub(pvec3_t a, pvec3_t b);
pvec3_t pvec3_scale(pvec3_t a, double s);
double  pvec3_dot(pvec3_t a, pvec3_t b);
pvec3_t pvec3_cross(pvec3_t a, pvec3_t b);

#endif
