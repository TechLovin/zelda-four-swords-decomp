// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80106ADC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x234 - 0x8];
    /* 0x234 */ s32 mDirection;
} UnkActor_80106ADC;

extern const f32 lbl_8053C2A0; /* 0.0f */
extern const f32 lbl_8053C2A4;
extern const f32 lbl_8053C2A8;
extern const f32 lbl_8053C2AC;
extern const f32 lbl_8053C2B0;

s32 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */
s32 fn_8022CAF8(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80234D94(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
