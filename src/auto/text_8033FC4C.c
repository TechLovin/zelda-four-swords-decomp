// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

f64 fn_8006FCD4(f64 x); // cos
f64 fn_8007023C(f64 x); // sin

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma cplusplus on

struct Mtx34f {
    Mtx34f() {}

    f32 m[3][4];
};

Mtx34f fn_8033FC4C(const Vec3f* scale, const Vec3f* rotation, const Vec3f* translation) {
    Mtx34f mtx;
    f32 sinXsinY, cosXsinZ, cosXcosZ;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(rotation->x);
    sinY = sinf(rotation->y);
    sinZ = sinf(rotation->z);
    cosX = cosf(rotation->x);
    cosY = cosf(rotation->y);
    cosZ = cosf(rotation->z);
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    cosXcosZ = cosX * cosZ;

    mtx.m[0][0] = scale->x * (cosY * cosZ);
    mtx.m[1][0] = scale->x * (cosY * sinZ);
    mtx.m[2][0] = scale->x * -sinY;
    mtx.m[0][1] = scale->y * (sinXsinY * cosZ - cosXsinZ);
    mtx.m[1][1] = scale->y * (sinXsinY * sinZ + cosXcosZ);
    mtx.m[2][1] = scale->y * (sinX * cosY);
    mtx.m[0][2] = scale->z * (cosXcosZ * sinY + sinX * sinZ);
    mtx.m[1][2] = scale->z * (cosXsinZ * sinY - sinX * cosZ);
    mtx.m[2][2] = scale->z * (cosX * cosY);
    mtx.m[0][3] = translation->x;
    mtx.m[1][3] = translation->y;
    mtx.m[2][3] = translation->z;
    return mtx;
}
