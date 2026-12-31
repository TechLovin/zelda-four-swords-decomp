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

// Sets a 3x4 matrix from its columns.
static inline void setMtxColumns(f32 (*mtx)[4], f32 xx, f32 xy, f32 xz, f32 yx, f32 yy, f32 yz,
                                 f32 zx, f32 zy, f32 zz, f32 tx, f32 ty, f32 tz) {
    mtx[0][0] = xx;
    mtx[1][0] = xy;
    mtx[2][0] = xz;
    mtx[0][1] = yx;
    mtx[1][1] = yy;
    mtx[2][1] = yz;
    mtx[0][2] = zx;
    mtx[1][2] = zy;
    mtx[2][2] = zz;
    mtx[0][3] = tx;
    mtx[1][3] = ty;
    mtx[2][3] = tz;
}

extern "C" void fn_8033FC4C(f32 (*mtx)[4], const Vec3f& scale, const Vec3f& rotation, const Vec3f& translation) {
    f32 tz, ty, tx;
    f32 zz, zy, zx;
    f32 yz, yy, yx;
    f32 xz, xy, xx;
    f32 sinXsinY, cosXsinZ, cosXcosZ;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(rotation.x);
    sinY = sinf(rotation.y);
    sinZ = sinf(rotation.z);
    cosX = cosf(rotation.x);
    cosY = cosf(rotation.y);
    cosZ = cosf(rotation.z);
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    cosXcosZ = cosX * cosZ;

    xx = scale.x * (cosY * cosZ);
    xy = scale.x * (cosY * sinZ);
    xz = scale.x * -sinY;
    yx = scale.y * (sinXsinY * cosZ - cosXsinZ);
    yy = scale.y * (sinXsinY * sinZ + cosXcosZ);
    yz = scale.y * (sinX * cosY);
    zx = scale.z * (cosXcosZ * sinY + sinX * sinZ);
    zy = scale.z * (cosXsinZ * sinY - sinX * cosZ);
    zz = scale.z * (cosX * cosY);
    tx = translation.x;
    ty = translation.y;
    tz = translation.z;

    mtx[0][0] = xx;
    mtx[1][0] = xy;
    mtx[2][0] = xz;
    mtx[0][1] = yx;
    mtx[1][1] = yy;
    mtx[2][1] = yz;
    mtx[0][2] = zx;
    mtx[1][2] = zy;
    mtx[2][2] = zz;
    mtx[0][3] = tx;
    mtx[1][3] = ty;
    mtx[2][3] = tz;
}
