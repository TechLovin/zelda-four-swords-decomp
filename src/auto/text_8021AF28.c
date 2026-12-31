// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x18[0x230];
    /* 0x248 */ s32 mState;
} UnkActor;

extern const f32 lbl_8053FCC8; /* 6.0f */

u8 fn_80219E04(UnkActor* self);
void fn_8021AFB8(UnkActor* self);
void fn_8021B1AC(UnkActor* self);

