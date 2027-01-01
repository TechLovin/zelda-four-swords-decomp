// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct JPABaseEmitter JPABaseEmitter;
typedef struct UnkStruct_801183BC UnkStruct_801183BC;

typedef struct UnkStruct_8012B0D8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x2C8 - 0x238];
    /* 0x2C8 */ Vec3f unk_0x2C8[4]; /* effect positions */
    /* 0x2F8 */ Vec3f unk_0x2F8[4];
    /* 0x328 */ JPABaseEmitter* unk_0x328[4];
    /* 0x338 */ JPABaseEmitter* unk_0x338[4];
    /* 0x348 */ JPABaseEmitter* unk_0x348[4];
    /* 0x358 */ u8 unk_0x358[0x3B8 - 0x358];
    /* 0x3B8 */ Vec3f unk_0x3B8[4];
} UnkStruct_8012B0D8;

extern const u8 lbl_8053CB60[4]; /* { 2, 0, 3, 1 } */
extern const f32 lbl_8053CB8C; /* 0.0f */
extern const f32 lbl_8053CB90;
extern const f32 lbl_8053CBB0; /* 0.5f */

void fn_801183BC(UnkStruct_801183BC* self);
UnkStruct_801183BC* fn_8011921C(void); /* returns a lazily constructed singleton */
u8 fn_8012A5EC(UnkStruct_8012B0D8* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkStruct_8012B0D8* actor, u32 soundId, s32 arg2);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_803865B8(s32 player);
u8 fn_80388EEC(s32 player);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

#pragma use_lmw_stmw on
