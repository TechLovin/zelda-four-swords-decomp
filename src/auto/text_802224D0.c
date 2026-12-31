// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x48[0x230 - 0x48];
    /* 0x230 */ s32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
} UnkActor;

extern const f32 lbl_8053FE70;
extern const f32 lbl_8053FEC0;

u8 fn_801D21F0(AnimPlayer* anim);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_802212AC(UnkActor* self);
void fn_80221334(UnkActor* self);
void fn_80221408(UnkActor* self);
void fn_8022149C(UnkActor* self, s32 state);
void fn_802216E8(UnkActor* self, s32 duration);
void fn_80222668(UnkActor* self, s32 state);
