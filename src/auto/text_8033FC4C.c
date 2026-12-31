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
    Mtx34f(f32 xx, f32 xy, f32 xz, f32 xw, f32 yx, f32 yy, f32 yz, f32 yw, f32 zx, f32 zy, f32 zz,
           f32 zw) {
        m[0][0] = xx;
        m[1][0] = yx;
        m[2][0] = zx;
        m[0][1] = xy;
        m[1][1] = yy;
        m[2][1] = zy;
        m[0][2] = xz;
        m[1][2] = yz;
        m[2][2] = zz;
        m[0][3] = xw;
        m[1][3] = yw;
        m[2][3] = zw;
    }

    f32 m[3][4];
};

extern "C" Mtx34f fn_8033FC4C(const Vec3f& scale, const Vec3f& rotation, const Vec3f& translation) {
    Mtx34f mtx;
    f32 sinX = sinf(rotation.x);
    f32 sinY = sinf(rotation.y);
    f32 sinZ = sinf(rotation.z);
    f32 cosX = cosf(rotation.x);
    f32 cosY = cosf(rotation.y);
    f32 cosZ = cosf(rotation.z);
    f32 sinXsinY = sinX * sinY;
    f32 cosXsinZ = cosX * sinZ;
    f32 cosXcosZ = cosX * cosZ;

    mtx.m[0][0] = scale.x * (cosY * cosZ);
    mtx.m[1][0] = scale.x * (cosY * sinZ);
    mtx.m[2][0] = scale.x * -sinY;
    mtx.m[0][1] = scale.y * (sinXsinY * cosZ - cosXsinZ);
    mtx.m[1][1] = scale.y * (sinXsinY * sinZ + cosXcosZ);
    mtx.m[2][1] = scale.y * (sinX * cosY);
    mtx.m[0][2] = scale.z * (cosXcosZ * sinY + sinX * sinZ);
    mtx.m[1][2] = scale.z * (cosXsinZ * sinY - sinX * cosZ);
    mtx.m[2][2] = scale.z * (cosX * cosY);
    mtx.m[0][3] = translation.x;
    mtx.m[1][3] = translation.y;
    mtx.m[2][3] = translation.z;
    return mtx;
}
