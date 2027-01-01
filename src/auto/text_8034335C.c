// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805422E8;
extern const f32 lbl_805422EC;
extern const f32 lbl_80542320;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_8013CC50(s32 layer, Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8022B7C4(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_802349EC(s32 player);
u8 fn_80234ECC(s32 player);
u8 fn_80238548(s32 player, s32 arg1, Vec3f* pos, s32 arg3);
s32 fn_8023DE58(s32 player); /* the player's layer */
s32 fn_8023ECF0(s32 player);
u8 fn_8023ED8C(s32 player);
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 index, f32 arg2, f32 arg3, u8 arg4);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);
