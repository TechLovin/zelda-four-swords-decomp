// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* JUtility::TColor */
struct JUTColor {
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct UnkStruct_8053ADA8 {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ s32 unk_0x19C;
    /* 0x1A0 */ s32 unk_0x1A0;
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x8];
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ s32 unk_0x1CC;
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ s16 unk_0x1DC;
    /* 0x1DE */ u8 unk_0x1DE[0x280 - 0x1DE];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ u8 unk_0x28C[0x8];
    /* 0x294 */ s8 unk_0x294;
    /* 0x295 */ u8 unk_0x295;
    /* 0x296 */ u8 unk_0x296;
    /* 0x297 */ u8 unk_0x297;
    /* 0x298 */ u8 unk_0x298;
    /* 0x299 */ u8 unk_0x299[0x2];
    /* 0x29B */ u8 unk_0x29B;
    /* 0x29C */ u8 unk_0x29C;
    /* 0x29D */ u8 unk_0x29D;
    /* 0x29E */ u8 unk_0x29E;
    /* 0x29F */ u8 unk_0x29F;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
}; // size 0x354

struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C;
    /* 0x235D */ u8 unk_0x235D;
    /* 0x235E */ u8 unk_0x235E;
    /* 0x235F */ u8 unk_0x235F;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;

void fn_80128C58(u8 arg0);
void fn_8013A884(const JUTColor* color);
void fn_80458F9C(void* self, u32 fadeCount);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

