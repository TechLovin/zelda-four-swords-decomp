// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

// Optional draw parameters of fn_802F745C.
typedef struct UnkDrawParams {
    /* 0x00 */ u8 mPaletteMap[0x18];
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F; // scale by the distance to the camera
} UnkDrawParams;

typedef struct UnkStruct_8013B3CC UnkStruct_8013B3CC;

extern UnkStruct_8013B3CC* lbl_8053AB10;
extern const f32 lbl_805414F8; /* 0.0f */
extern const f32 lbl_805414FC;
extern const f32 lbl_80541500;
extern const f32 lbl_80541518; /* 1.0f */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_8013B3CC(UnkStruct_8013B3CC* self, Mtx mtx);
void fn_8013B3F0(UnkStruct_8013B3CC* self);

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ a = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ b = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ c = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ d = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ e = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ f = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = a;
    *(__vec2x32float__*)&dst[0][2] = b;
    *(__vec2x32float__*)&dst[1][0] = c;
    *(__vec2x32float__*)&dst[1][2] = d;
    *(__vec2x32float__*)&dst[2][0] = e;
    *(__vec2x32float__*)&dst[2][2] = f;
}

static inline void Mtx_scaleAll(Mtx mtx, f32 scale) {
    mtx[0][0] *= scale;
    mtx[1][0] *= scale;
    mtx[2][0] *= scale;
    mtx[0][1] *= scale;
    mtx[1][1] *= scale;
    mtx[2][1] *= scale;
    mtx[0][2] *= scale;
    mtx[1][2] *= scale;
    mtx[2][2] *= scale;
    mtx[0][3] *= scale;
    mtx[1][3] *= scale;
    mtx[2][3] *= scale;
}

static inline f32 getDepthScale(f32 z) {
    f32 maxZ = lbl_80541500;
    f32 distance = lbl_805414FC;

    return distance / (distance - (z >= maxZ ? maxZ : z));
}

void fn_802F91AC(void* self, const Vec3f* pos, const UnkDrawParams* params, u8* isMtxSet, f32 offset) {
    Mtx mtx;

    *isMtxSet = FALSE;
    if ((params != NULL && params->mMtx != NULL) ||
        (lbl_805414F8 != pos->z && (params == NULL || params->unk_0x1F))) {
        if (params != NULL && params->mMtx != NULL) {
            Mtx_copy(*params->mMtx, mtx);
            if (lbl_805414F8 == mtx[0][0] && lbl_805414F8 == mtx[1][1] && lbl_805414F8 == mtx[2][2]) {
                mtx[0][0] = lbl_80541518;
                mtx[1][1] = lbl_80541518;
                mtx[2][2] = lbl_80541518;
            }
        } else {
            fn_80046898(mtx);
        }
        if (lbl_805414F8 != pos->z && (params == NULL || params->unk_0x1F)) {
            Mtx_scaleAll(mtx, getDepthScale(pos->z));
        }
        mtx[0][3] += pos->x;
        mtx[1][3] += pos->y + offset;
        mtx[2][3] += pos->z + offset;
        fn_8013B3CC(lbl_8053AB10, mtx);
        *isMtxSet = TRUE;
    } else {
        fn_8013B3F0(lbl_8053AB10);
    }
}
