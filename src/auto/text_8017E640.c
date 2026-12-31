// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8017EAB4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x14];
    /* 0x3C */ Vec3f unk_0x3C;
    /* 0x48 */ u8 unk_0x48[0x74];
    /* 0xBC */ u8 unk_0xBC;
    /* 0xBD */ u8 unk_0xBD;
    /* 0xBE */ u8 unk_0xBE;
    /* 0xBF */ u8 unk_0xBF[0x35];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_8017EAB4;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x8];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

typedef struct UnkRect_8017EB94 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkRect_8017EB94;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053DD28;

extern u8 fn_8030C2A8(void* self, const Vec3f* pos);

static inline u8 isInCamera(UnkStruct_8053AB10_24* camera, f32 x, f32 y) {
    Vec3f pos;

    pos.x = x;
    pos.y = y;
    pos.z = lbl_8053DD28;
    return fn_8030C2A8(camera, &pos);
}


void fn_8017EAB4(UnkStruct_8017EAB4* self) {
    self->unk_0xF4 |= 1;
    self->unk_0x24 = 1;
}

void fn_8017EACC(UnkStruct_8017EAB4* self, u8 arg1, u8 arg2, u8 arg3) {
    self->unk_0xBC = arg1;
    self->unk_0xBD = arg2;
    self->unk_0xBE = arg3;
}

void fn_8017EADC(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8017EAF8(UnkStruct_8017EAB4* self, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&self->unk_0x3C.x = xy;
    self->unk_0x3C.z = z;
}

void fn_8017EB0C(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

BOOL fn_8017EB1C(f32 arg0) {
    UnkStruct_8053AB10_30* obj = lbl_8053AB10->unk_0x30;

    if (obj->unk_0x284 == 0) {
        obj->unk_0x284 = 1;
        obj->unk_0x28C = arg0;
    }
    return FALSE;
}

#pragma cplusplus on
BOOL fn_8017EB44(const Vec3f* __restrict pos) {
    u8 result = FALSE;
    UnkStruct_8053AB10_24* obj = lbl_8053AB10->unk_0x24;

    if (obj->unk_0x7F5 == 0) {
        u8 started;
        f32 x;
        f32 y;
        f32 z;

        obj->unk_0x7F4 = started = TRUE;
        x = pos->x;
        obj->unk_0x7F8 = 4;
        y = pos->y;
        obj->unk_0x7FC.x = x;
        z = pos->z;
        obj->unk_0x7FC.y = y;
        obj->unk_0x7FC.z = z;
        obj->unk_0x7F6 = result;
        result = started;
    }
    return result;
}

#pragma exceptions on
BOOL fn_8017EB94(const UnkRect_8017EB94* rect) {
    UnkStruct_8053AB10_24* obj = lbl_8053AB10->unk_0x24;
    BOOL result = FALSE;
    Vec3f end;
    Vec3f start;

    fn_8017EB0C(&start, rect->x0, rect->y0, lbl_8053DD28);
    if (fn_8030C2A8(obj, &start)) {
        fn_8017EB0C(&end, rect->x1, rect->y1, lbl_8053DD28);
        if (fn_8030C2A8(obj, &end)) {
            result = TRUE;
        }
    }
    return result;
}
#pragma exceptions reset

