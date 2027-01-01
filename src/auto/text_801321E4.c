// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ u32 mState;
    /* 0x238 */ s32 unk_0x238;
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x17D - 0x17A];
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E[0x1D4 - 0x17E];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x7F4 - 0x1DC];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ u8 unk_0x7FC[0x808 - 0x7FC];
    /* 0x808 */ f32 unk_0x808;
    /* 0x80C */ f32 unk_0x80C;
    /* 0x810 */ f32 unk_0x810;
    /* 0x814 */ f32 unk_0x814;
    /* 0x818 */ u8 unk_0x818[0x840 - 0x818];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ f32 unk_0x844;
    /* 0x848 */ f32 unk_0x848;
    /* 0x84C */ f32 unk_0x84C;
    /* 0x850 */ f32 unk_0x850;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CD00; // 1.0f
extern const f32 lbl_8053CD18; // 96.0f
extern const f32 lbl_8053CD1C;
extern const f32 lbl_8053CD20;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F666C(void* manager, s32 id);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = x0;
        camera->unk_0x80C = y0;
        camera->unk_0x810 = x1;
        camera->unk_0x814 = y1;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestUnk7F5(UnkStruct_8053AB10_24* camera) {
    if (camera->unk_0x7F4 == 0) {
        camera->unk_0x7F5 = 1;
    }
}

static inline void setCameraRange(UnkStruct_8053AB10_24* camera, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = x0;
        camera->unk_0x848 = y0;
        camera->unk_0x84C = x1;
        camera->unk_0x850 = y1;
        camera->unk_0x854 = lbl_8053CD00;
        camera->unk_0x1D4 = lbl_8053CD20;
        camera->unk_0x1D8 = lbl_8053CD20;
    }
}
