// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class J2DPicture {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPicture();
};

/* A layout pane and its movement (see fn_80402940). */
class UnkPane {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkPane();
};

struct JKRHeap;

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
}; /* only the start is known */

/* The object lbl_8053ADB8 points to; it's larger than this (see text_803D5554.c) */
struct UnkClass_803D5090 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPicture* unk_0x04; /* the class of these two is a guess: only their virtual destructor is known */
    /* 0x08 */ J2DPicture* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x14 - 0x0C];
    /* 0x14 */ UnkPane* unk_0x14;
    /* 0x18 */ UnkPane* unk_0x18;
    /* 0x1C */ UnkPane* unk_0x1C[2];
    /* 0x24 */ UnkPane* unk_0x24;
    /* 0x28 */ UnkPane* unk_0x28;
    /* 0x2C */ UnkPane* unk_0x2C[8];
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804B0288[]; /* UnkClass_803D5090 vtable */
extern UnkClass_803D5090* lbl_8053ADB8; /* the only instance */

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset
