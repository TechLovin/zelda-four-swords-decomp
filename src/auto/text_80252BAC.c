/* Functions from 0x80252BAC to 0x80252FC0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

static inline void Vec3f_Copy(Vec3f *dst, const Vec3f *src) {
    __vec2x32float__ xy = *(const __vec2x32float__ *)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__ *)&dst->x = xy;
}

static inline void Vec3f_Add(Vec3f *dst, const Vec3f *src) {
    *(__vec2x32float__ *)&dst->x = *(__vec2x32float__ *)&dst->x + *(const __vec2x32float__ *)&src->x;
    dst->z += src->z;
}

#define HISTORY_COUNT 49

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u8 unk_0xB4;
} UnkBF0;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f unk_0x008;
    /* 0x014 */ u8 unk_0x014[0x24];
    /* 0x038 */ Vec3f mHistory[HISTORY_COUNT];
    /* 0x284 */ u8 unk_0x284[HISTORY_COUNT];
    /* 0x2B5 */ u8 unk_0x2B5[0x1B];
    /* 0x2D0 */ Vec3f unk_0x2D0;
    /* 0x2DC */ Vec3f unk_0x2DC;
    /* 0x2E8 */ Vec3f unk_0x2E8;
    /* 0x2F4 */ u8 unk_0x2F4[0x140];
    /* 0x434 */ u8 unk_0x434;
    /* 0x435 */ u8 unk_0x435;
    /* 0x436 */ u8 unk_0x436[0x7BA];
    /* 0xBF0 */ UnkBF0 *unk_0xBF0;
    /* 0xBF4 */ u8 unk_0xBF4[0x622];
    /* 0x1216 */ u8 unk_0x1216;
} UnkActor;

static inline void UnkActor_PushHistory(UnkActor *actor) {
    s32 i;

    if (actor->unk_0x1216 == 0) {
        for (i = HISTORY_COUNT - 1; i > 0; i--) {
            Vec3f_Copy(&actor->mHistory[i], &actor->mHistory[i - 1]);
            actor->unk_0x284[i] = actor->unk_0x284[i - 1];
        }
        Vec3f_Copy(&actor->mHistory[0], &actor->unk_0x008);
        actor->unk_0x284[0] = actor->unk_0xBF0->unk_0xB4;
    }
}

void fn_80252F40(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD28) = arg1;
}

s32 fn_80252F48(s32 arg0) {
    return arg0 + 0x11B4;
}

void fn_80252F50(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x29C) = arg1;
}

void fn_80252F5C(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x298) = arg1;
}

s32 fn_80252F68(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x294);
}

s32 fn_80252F74(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x290);
}

void fn_80252F80(void *arg0, const Vec3f *arg1, s32 arg2, s32 arg3, u8 arg4) {
    Vec3f_Copy(&M2C_FIELD(arg0, Vec3f *, 0x2C4), arg1);
    M2C_FIELD(arg0, s32 *, 0x3E0) = arg2;
    M2C_FIELD(arg0, s32 *, 0xD00) = arg3;
    if (arg3 == 1) {
        M2C_FIELD(arg0, u8 *, 0xCFE) = 1;
    } else {
        M2C_FIELD(arg0, u8 *, 0xCFE) = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xD04) = arg4;
}

void fn_80252FBC(void) {

}
