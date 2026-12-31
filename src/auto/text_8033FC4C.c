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

typedef struct {
    f32 m[3][4];
} Mtx34f;

void fn_8033FC4C(f32 (*mtx)[4], const f32* scale, const f32* rotation, const f32* translation) {
    f32 sinXsinY, cosXsinZ, cosXcosZ;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = (f32)fn_8007023C(rotation[0]);
    sinY = (f32)fn_8007023C(rotation[1]);
    sinZ = (f32)fn_8007023C(rotation[2]);
    cosX = (f32)fn_8006FCD4(rotation[0]);
    cosY = (f32)fn_8006FCD4(rotation[1]);
    cosZ = (f32)fn_8006FCD4(rotation[2]);
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    cosXcosZ = cosX * cosZ;

    mtx[0][0] = scale[0] * (cosY * cosZ);
    mtx[1][0] = scale[0] * (cosY * sinZ);
    mtx[2][0] = scale[0] * -sinY;
    mtx[0][1] = scale[1] * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scale[1] * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scale[1] * (sinX * cosY);
    mtx[0][2] = scale[2] * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scale[2] * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scale[2] * (cosX * cosY);
    mtx[0][3] = translation[0];
    mtx[1][3] = translation[1];
    mtx[2][3] = translation[2];
}
