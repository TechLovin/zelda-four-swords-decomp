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

void fn_8033FC4C(f32 (*mtx)[4], const f32* scale, const f32* rotation, const f32* translation) {
    f32 sinX = sinf(rotation[0]);
    f32 sinY = sinf(rotation[1]);
    f32 sinZ = sinf(rotation[2]);
    f32 cosX = cosf(rotation[0]);
    f32 cosY = cosf(rotation[1]);
    f32 cosZ = cosf(rotation[2]);
    f32 cosXsinZ = cosX * sinZ;
    f32 cosXcosZ = cosX * cosZ;
    f32 scaleX = scale[0];
    f32 scaleY = scale[1];
    f32 scaleZ = scale[2];
    f32 transX = translation[0];
    f32 transY = translation[1];
    f32 transZ = translation[2];

    mtx[0][0] = scaleX * (cosY * cosZ);
    mtx[1][0] = scaleX * (cosY * sinZ);
    mtx[2][0] = scaleX * -sinY;
    mtx[0][1] = scaleY * (sinX * sinY * cosZ - cosXsinZ);
    mtx[1][1] = scaleY * (sinX * sinY * sinZ + cosXcosZ);
    mtx[2][1] = scaleY * (sinX * cosY);
    mtx[0][2] = scaleZ * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scaleZ * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scaleZ * (cosX * cosY);
    mtx[0][3] = transX;
    mtx[1][3] = transY;
    mtx[2][3] = transZ;
}
