// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0xB7];
    /* 0xB7 */ u8 unk_0xB7;
} UnkBF0;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec2f mPos;
    /* 0x0010 */ u8 unk_0x10[0x35C - 0x10];
    /* 0x035C */ Vec3f unk_0x35C;
    /* 0x0368 */ f32 unk_0x368;
    /* 0x036C */ f32 unk_0x36C;
    /* 0x0370 */ u8 unk_0x370[0x38C - 0x370];
    /* 0x038C */ Vec2f unk_0x38C; /* speed factors of this frame */
    /* 0x0394 */ u8 unk_0x394[0x3B4 - 0x394];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3C1 - 0x3B8];
    /* 0x03C1 */ u8 unk_0x3C1; /* no x movement */
    /* 0x03C2 */ u8 unk_0x3C2; /* no y movement */
    /* 0x03C3 */ u8 unk_0x3C3[0xBF0 - 0x3C3];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0x1216 - 0xBF4];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern f32 lbl_80539D44[]; // __float_epsilon

u16 fn_8022461C(Vec2f* pos, s32 layer); /* the tile type at a position */
u8 fn_8022B244(void);
f32 fn_8022C76C(s32 index); /* y input */
f32 fn_8022C82C(s32 index); /* x input */
s32 fn_802416C4(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
void fn_8024B298(UnkPlayer* player, s32 index, Vec2f* pos);
UnkScene* fn_802D6A9C(void);

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 getLayerFlag(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}
