// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; // step of the sequence
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C; // frames since step 2 started
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ f32 unk_0x20;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern u8 lbl_8053ABB0;
extern void* lbl_8053AD70;
extern const f32 lbl_8053E440; /* 0.0f */
extern const f32 lbl_8053E444;
extern const f32 lbl_8053E448;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_80134FC4(void* self, u8 arg1);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8019DC5C(UnkActor* self);
void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
void fn_8022ADCC(void);
void fn_8022ADE4(void);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_8037AE30(void* self);
