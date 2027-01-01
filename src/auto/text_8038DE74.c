// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_8038DE74 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayer;
    /* 0x238 */ u8 unk_0x238[0x260 - 0x238];
    /* 0x260 */ s32 mMessageId;
    /* 0x264 */ u8 unk_0x264[0x270 - 0x264];
    /* 0x270 */ s32 mChildId;
    /* 0x274 */ s32 mFlags[10]; /* scene flag of each player, 0: none */
    /* 0x29C */ s32 mItem;      /* 12: nothing to give */
} UnkActor_8038DE74;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022F340(s32 index);
s32 fn_8023725C(s32 player);
s32 fn_802373EC(s32 player);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_8038470C(s32 player, s32 messageId);
u8 fn_80388CAC(s32 player, s32 id);
