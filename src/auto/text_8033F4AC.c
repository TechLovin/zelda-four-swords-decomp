// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

extern "C" {
extern const f32 lbl_80542258; // 0.1f
extern const f32 lbl_8054225C; // 0.5f
extern const f32 lbl_80542260; // 0.0f
extern const f32 lbl_80542264;
}

struct UnkBox {
    f32 getCenterX() const { return lbl_8054225C * (left - right) + right; }
    f32 getCenterY() const { return lbl_8054225C * (top - bottom) + bottom; }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x239];
    /* 0x239 */ u8 unk_0x239; // one bit per player
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x11C - 0x8];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mTimer; // frames to the next hit on the players
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 mState;
};

extern "C" {
extern void* lbl_8053AAF8;
extern UnkStruct_80529DEC lbl_80529DEC;

void fn_80136798(void* self, s32 arg1, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_8022CA6C(s32 player, s32 arg1, u8 arg2);
u8 fn_8022F478(s32 player);
u8 fn_8022F514(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80236A18(s32 player);
u8 fn_80236D14(s32 player);
void fn_8023764C(s32 player, s32 arg1);
s32 fn_80237810(s32 player);
u8 fn_80238548(s32 player, s32 arg1, Vec2f* pos, s32 arg3);
s32 fn_8023DE58(s32 player); // the player's layer
Vec2f* fn_8023E724(s32 player); // the player's position
u8 fn_8023F264(s32 player);
UnkScene* fn_802D6A9C(void);
void fn_802D9FF4(UnkScene* self, s32 arg1, s32 arg2);
}
#pragma cplusplus reset
