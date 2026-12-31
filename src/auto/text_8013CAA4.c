// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8013CAA4 {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ Mtx unk_0x68;
} UnkStruct_8013CAA4;

extern const f32 lbl_8053CE00; /* 0.0f */
extern const f32 lbl_8053CE04; /* 1.0f */
extern const f32 lbl_8053CE08; /* pi */
extern const f32 lbl_8053CE0C; /* -1.0f */

void fn_8010F668(Mtx dst, const Vec3f* axis, f32 angle); /* rotation around an axis */
void fn_800EF0A4(const Mtx src, Mtx dst);

static inline void setTrans(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
}

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

u8 fn_8013CAA4(UnkStruct_8013CAA4* self, f32 angle) {
    BOOL result = FALSE;

    if (self != NULL) {
        Mtx mtx;
        Vec3f axis;

        mtx[0][3] = lbl_8053CE00;
        mtx[1][3] = lbl_8053CE00;
        mtx[2][3] = lbl_8053CE00;
        setVec3f(&axis, lbl_8053CE00, lbl_8053CE04, lbl_8053CE04);
        fn_8010F668(mtx, &axis, angle + lbl_8053CE08);
        mtx[0][0] *= lbl_8053CE0C;
        mtx[0][1] *= lbl_8053CE0C;
        mtx[0][2] *= lbl_8053CE0C;
        fn_800EF0A4(mtx, self->unk_0x68);
        result = TRUE;
    }
    return result;
}
