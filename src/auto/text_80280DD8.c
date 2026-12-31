/* Functions from 0x80280DD8 to 0x80280E44, found by decomp-toolkit. */
#include "common.h"

typedef struct PSVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PSVec3f;

typedef struct UnkVec3f_80280DD8 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f_80280DD8;

typedef struct UnkChild_80280DD8 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_80280DD8;

typedef struct UnkObject_80280DD8 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkVec3f_80280DD8 unk_0x0008;
    /* 0x0014 */ u8 unk_0x0014[0x450];
    /* 0x0464 */ s32 unk_0x0464;
    /* 0x0468 */ u8 unk_0x0468[0xC];
    /* 0x0474 */ UnkVec3f_80280DD8 unk_0x0474;
    /* 0x0480 */ u8 unk_0x0480[0x4];
    /* 0x0484 */ u8 unk_0x0484;
    /* 0x0485 */ u8 unk_0x0485[0xECB];
    /* 0x1350 */ UnkChild_80280DD8* unk_0x1350;
} UnkObject_80280DD8;

extern const f32 lbl_80540360; /* 0.0f */

static inline void PSVec3f_sub(PSVec3f* dst, const PSVec3f* src) {
    dst->xy = dst->xy - src->xy;
    dst->z -= src->z;
}
