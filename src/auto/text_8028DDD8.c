// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8028DDD8 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ s32 unk_0x90; /* the low 4 bits select the axis */
} UnkStruct_8028DDD8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
s32 fn_8022E970(s32 index);
s32 fn_8022F340(s32 index);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
