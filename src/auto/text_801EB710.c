// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
} UnkEffect;

/* ring of seven effects around a center one, constructed by fn_801EB950 */
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x34 - 0x14];
    /* 0x34 */ UnkEffect* mEffects[7];
    /* 0x50 */ UnkEffect* mCenterEffect;
    /* 0x54 */ f32 mAlpha;
    /* 0x58 */ f32 mTargetAlpha;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5E */ s16 mAngle;
} UnkStruct_801EB950;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F678; /* 0.0f */
extern const f32 lbl_8053F67C; /* 1.0f */
extern const f32 lbl_8053F698; /* 14.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

