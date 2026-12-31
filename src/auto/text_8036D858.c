// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3_8036D858 {
    f32 x, y, z;
} Vec3_8036D858;

typedef struct UnkLeaf_8036D858 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3_8036D858 mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ u8 unk_0x230;
} UnkLeaf_8036D858;

typedef struct UnkManager_8036D858 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkLeaf_8036D858* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_8036D858;

extern const f32 lbl_80542D10; /* 57.0f */
extern const f32 lbl_80542D14;

UnkManager_8036D858* fn_801F856C(void); /* actor manager */
f32 fn_80047204(const Vec3_8036D858* a, const Vec3_8036D858* b); /* distance */

static inline s32 getCount(const UnkManager_8036D858* self) { return self->mCount; }

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}
