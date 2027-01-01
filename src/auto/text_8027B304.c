// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mDirection;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x458 - 0x3B8];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0xBF4 - 0x459];
    /* 0x0BF4 */ s32 unk_0x0BF4;
    /* 0x0BF8 */ u8 unk_0x0BF8[0x117C - 0xBF8];
    /* 0x117C */ s32 unk_0x117C[8];
    /* 0x119C */ u8 unk_0x119C[4][4];
    /* 0x11AC */ s32 unk_0x11AC;
    /* 0x11B0 */ s32 unk_0x11B0;
    /* 0x11B4 */ Vec3f unk_0x11B4;
    /* 0x11C0 */ s16 unk_0x11C0;
    /* 0x11C2 */ u8 unk_0x11C2[0x12B8 - 0x11C2];
    /* 0x12B8 */ UnkEffect* unk_0x12B8;
    /* 0x12BC */ UnkEffect* unk_0x12BC;
} UnkPlayer;

extern const f32 lbl_80540288; /* 1.0f */
extern const f32 lbl_805402A8; /* 4.0f */
extern const f32 lbl_805402D8; /* 16.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
void fn_8027EB04(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
