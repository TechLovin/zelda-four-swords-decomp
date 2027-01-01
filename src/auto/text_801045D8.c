// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

/* same actor as in text_80104934.c */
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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; /* kind: 0 shown, 1 hidden, 2 opened by a player */
    /* 0x238 */ s32 unk_0x238; /* index in the tables */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244; /* in the way? */
    /* 0x245 */ u8 unk_0x245; /* step */
    /* 0x246 */ u8 unk_0x246; /* sound to start: 0 none */
};

struct UnkStruct_8049C3B8 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x2 */ s16 unk_0x2;
    /* 0x4 */ s16 unk_0x4;
};

/* the .rodata of the original file, addressed from its start */
struct UnkStruct_80463C30 {
    /* 0x000 */ u8 unk_0x000[0x220];
    /* 0x220 */ s32 unk_0x220[9];
    /* 0x244 */ u8 unk_0x244[0x268 - 0x244];
    /* 0x268 */ f32 unk_0x268[9];
    /* 0x28C */ u32 unk_0x28C[9]; /* sound ids */
};

extern "C" {
extern void* lbl_8053AAF8;
extern void* lbl_8053AF80; /* sound manager */
extern UnkStruct_8049C3B8 lbl_8049C3B8;
extern const UnkStruct_80463C30 lbl_80463C30;
extern const f32 lbl_8053C1F8; /* 0.0f */
extern const f32 lbl_8053C1FC;
extern const f32 lbl_8053C210;
extern const f32 lbl_8053C214;
extern const f32 lbl_8053C218;
extern const f32 lbl_8053C21C;
extern const f32 lbl_8053C220;
extern const f32 lbl_8053C224;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}
#pragma cplusplus reset
