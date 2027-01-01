// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

class UnkScene {
public:
    u8 getUnk_0x131DF(s32 layer) const { return unk_0x131DF[layer]; }

    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xC4 - 0x48];
    /* 0x0C4 */ u8 unk_0x0C4; // nonzero: follows mPlayer
    /* 0x0C5 */ u8 unk_0x0C5[0xC8 - 0xC5];
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x114 - 0xCC];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x238 - 0x11D];
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245; // the height has been moved into mPos.y
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540E48; /* 0.0f */
extern const f32 lbl_80540E60;
extern const f32 lbl_80540E64;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80226AE0(const Vec3f* pos, s32 layer);
u8 fn_8023BCD4(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
Vec3f* fn_8023E7B0(s32 player);
UnkScene* fn_802D6A9C(void);
void fn_802D7310(UnkScene* self, s32 index, u8 set);
void fn_802CF814(UnkActor* self);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
