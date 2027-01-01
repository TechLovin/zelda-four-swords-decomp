// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_802E57E0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x114 - 0x96];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ void* unk_0x230[16];
    /* 0x270 */ void* unk_0x270[16];
    /* 0x2B0 */ UnkEffect* unk_0x2B0[16];
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 mColumns;
    /* 0x2F8 */ s32 mRows;
    /* 0x2FC */ s32 unk_0x2FC;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ u8 unk_0x304[0x308 - 0x304];
    /* 0x308 */ s32 unk_0x308;
} UnkActor_802E57E0;

extern const f32 lbl_80541208; /* 1.0f */
extern const f32 lbl_80541210; /* 16.0f */
extern const f32 lbl_80541214; /* -8.0f */
extern const f32 lbl_80541218; /* 8.0f */
extern const f32 lbl_8054121C; /* -7.0f */
extern const f32 lbl_80541220; /* 7.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}
