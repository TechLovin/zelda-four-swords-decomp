// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_801C283C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_801C283C;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x178];
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x67A];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x8];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0;
extern const f32 lbl_8053EE04;
extern const f32 lbl_8053EE08;

u8 fn_8030C210(UnkStruct_8053AB10_24* self, Vec3f* pos);
void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void startFade(UnkStruct_8053AB10_30* fade, f32 speed) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = speed;
    }
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x, f32 y) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7FC.x = x;
        camera->unk_0x7FC.y = y;
        camera->unk_0x7FC.z = lbl_8053EE08;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestUnk7F8At(UnkStruct_8053AB10_24* camera, s32 value, const Vec3f* pos) {
    f32 y;
    f32 x;

    x = pos->x;
    y = pos->y;
    requestUnk7F8(camera, value, x, y);
}

static inline void requestUnk178(UnkStruct_8053AB10_24* camera) {
    if (camera->unk_0x179 == 0) {
        camera->unk_0x178 = 1;
    }
}

static inline void showAt(const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    fn_8043E7CC(lbl_8053AED0, &copy);
}

void fn_801C283C(UnkStruct_801C283C* self) {
    Vec3f pos;

    switch (self->unk_0x248) {
    case 0:
    case 1:
    case 2:
    case 13:
    case 23:
        return;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        if (self->unk_0x230 & 0x2000) {
            startFade(lbl_8053AB10->unk_0x30, lbl_8053EE04);
            requestUnk7F8At(lbl_8053AB10->unk_0x24, 4, &self->mPos);
        }
        break;
    default:
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        requestUnk178(lbl_8053AB10->unk_0x24);
        break;
    }

    Vec3f_copy(&pos, &self->mPos);
    showAt(&pos);
}
