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

extern f32 lbl_8053C2A0; /* 0.0f */
extern f32 lbl_8053C2A4;
extern f32 lbl_8053C2A8;
extern f32 lbl_8053C2AC;
extern f32 lbl_8053C2B0;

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

void fn_80106ADC(UnkActor_80106ADC* self, s32 strength) {
    Vec3f velocity;
    f32 speed;
    s32 i;

    Vec3f_set(&velocity, lbl_8053C2A0, lbl_8053C2A0, lbl_8053C2A0);
    speed = lbl_8053C2A4;
    switch (strength) {
        case 2:
            speed *= lbl_8053C2A8;
            /* fallthrough */
        case 1:
            switch (self->mDirection) {
                case 3:
                    Vec3f_set(&velocity, lbl_8053C2A0, lbl_8053C2AC, lbl_8053C2A0);
                    break;
                case 2:
                    Vec3f_set(&velocity, lbl_8053C2A0, lbl_8053C2B0, lbl_8053C2A0);
                    break;
                case 1:
                    Vec3f_set(&velocity, -speed, lbl_8053C2A0, lbl_8053C2A0);
                    break;
                case 0:
                    Vec3f_set(&velocity, speed, lbl_8053C2A0, lbl_8053C2A0);
                    break;
            }
            break;
    }

    for (i = 0; i < 4; i++) {
        if (self->mLayer == fn_8023DE58(i) && fn_8023F264(i) && !fn_80234D94(i) && !fn_8022D75C(i) &&
            !fn_80230188(i) && (fn_8022CAF8(i) != 4 || !fn_8022F478(i))) {
            s32 layer = fn_8023DE58(i);
            u16 tile = fn_80226850(fn_8023E724(i), layer);
            if (tile != 0x3EE && tile != 0x3EF) {
                fn_8023DFF4(i, &velocity);
            }
        }
    }
}
