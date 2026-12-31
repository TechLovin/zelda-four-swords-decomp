// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802189AC {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x014[0x80];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 pad_0x096[0x86];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x11B];
    /* 0x238 */ s32 unk_0x238;
} UnkActor_802189AC;

typedef struct UnkStruct_802189AC {
    /* 0x00 */ UnkActor_802189AC* mActor;
} UnkStruct_802189AC;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F7818(void* manager, s32 type, s32 layer, UnkActor_802189AC** actors, s32 arg4);

extern const f32 lbl_8053FC54;
