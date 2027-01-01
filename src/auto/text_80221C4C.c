// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
}; // size 0x38

struct UnkClass_800F8210 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 mType;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s16 unk_0x14;
    /* 0x16 */ u8 unk_0x16;
}; // size 0x18

/* same actor as in text_8022149C.c */
struct UnkActor {
    void setState(s32 state) {
        mTimer = 0;
        mState = state;
    }

    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; /* how long state 3 waits */
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ s32 unk_0x2B8; /* number of hits on the ground so far */
    /* 0x2BC */ UnkClass_800F8210 unk_0x2BC;
};

extern "C" {
extern void* lbl_8053AAF8;
extern const f32 lbl_8053FE70;
extern const f32 lbl_8053FEA0; /* 0.0f */
extern const f32 lbl_8053FEA4;
extern const f32 lbl_8053FEA8;
extern const f32 lbl_8053FEAC;
extern const f32 lbl_8053FEB0;
extern const f32 lbl_8053FEB4;
extern const f32 lbl_8053FEB8;

void fn_800F8210(UnkClass_800F8210* self, s32 layer, const Vec3f& pos, u8 type);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f& pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801D21F0(AnimPlayer* anim); /* animation finished? */
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
void fn_802212AC(UnkActor* self);
void fn_80221334(UnkActor* self);
void fn_80221408(UnkActor* self);
void fn_8022149C(UnkActor* self, s32 state);
void fn_802216E8(UnkActor* self, s32 duration);
u8 fn_80225614(const Vec3f* pos, s32 layer);
u8 fn_802258D4(const Vec3f* pos, s32 layer);
void* fn_802D6A9C(void); /* scene */
void fn_802D79E8(void* scene, s32 layer, s32 arg2, f32 arg3, f32 arg4);
}
#pragma cplusplus reset
