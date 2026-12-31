// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x244 - 0x18];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x260 - 0x248];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x268 - 0x264];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s32 unk_0x270; /* a player is in range */
    /* 0x274 */ s32 mPlayer;   /* that player, or its leader; -1 if none */
    /* 0x278 */ u8 unk_0x278[0x27C - 0x278];
    /* 0x27C */ s32 unk_0x27C;
} UnkActor;

extern const f32 lbl_805425D8; /* 0.0f */
extern const f32 lbl_80542618;
extern const f32 lbl_8054261C;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_8022CAF8(s32 player);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
