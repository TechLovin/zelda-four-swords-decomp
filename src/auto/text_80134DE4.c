// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* JUTGamePad::CRumble */
typedef struct CRumble {
    /* 0x00 */ u32 mFrame;
    /* 0x04 */ u32 mLength;
    /* 0x08 */ u8* mData;
    /* 0x0C */ u32 mFrameCount;
    /* 0x10 */ u32 unk_0x10;
} CRumble; // size 0x14

typedef struct JUTGamePad {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ CRumble mRumble;
    /* 0x7C */ s16 mPortNum;
} JUTGamePad;

typedef struct UnkStruct_80134DE4 {
    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ s32 unk_0x108; // rumble frames left
    /* 0x10C */ s32 unk_0x10C; // playing a pattern
} UnkStruct_80134DE4;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x246];
    /* 0x246 */ u8 unk_0x246; // rumble enabled
    /* 0x247 */ u8 unk_0x247[0x354 - 0x247];
} UnkStruct_80529DEC; // size 0x354

// Rumble patterns: frame count, then one bit per frame.
typedef struct UnkStruct_8049ED88 {
    /* 0x000 */ void* unk_0x000[0xD0 / 4];
    /* 0x0D0 */ u8 unk_0x0D0[0x88];
    /* 0x158 */ u8 unk_0x158[0x10];
    /* 0x168 */ u8 unk_0x168[0x10];
    /* 0x178 */ u8 unk_0x178[0x10];
    /* 0x188 */ u8 unk_0x188[0x10];
} UnkStruct_8049ED88;

extern UnkStruct_8049ED88 lbl_8049ED88;
extern UnkStruct_80529DEC lbl_80529DEC;

void fn_8008E1FC(CRumble* self, u8* data, s32 rumble, u32 length); /* JUTGamePad::CRumble::startPatternedRumble */
JUTGamePad* fn_8008E328(s32 port);                                 /* JUTGamePad::getGamePad */
