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

typedef struct UnkClass_8037B0B8 {
    /* 0x0 */ void** mVtable;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void* unk_0x8;
    /* 0xC */ u8 unk_0xC;
} UnkClass_8037B0B8; // size 0x10

typedef struct UnkStruct_80134D20 {
    /* 0x000 */ u8 unk_0x000[0x4C];
    /* 0x04C */ s32 unk_0x04C;
    /* 0x050 */ u8 unk_0x050[0xA0 - 0x50];
    /* 0x0A0 */ void* unk_0x0A0;
    /* 0x0A4 */ u8 unk_0x0A4[0x108 - 0xA4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ s32 unk_0x10C;
} UnkStruct_80134D20;

extern UnkClass_8037B0B8* lbl_8053AD70;

void fn_8008DF30(s32 port, u8 stopHard);     /* JUTGamePad::CRumble::stopMotor */
void fn_8008E2B8(CRumble* self, s16 port);   /* JUTGamePad::CRumble::stopPatternedRumble */
JUTGamePad* fn_8008E328(s32 port);           /* JUTGamePad::getGamePad */
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_804593D4(void* self);

