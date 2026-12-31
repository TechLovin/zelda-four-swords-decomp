// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_8010D6F0 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_8010D6F0;

typedef struct UnkObject_8010D6F0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x274 - 0x004];
    /* 0x274 */ AnimPlayer_8010D6F0 mAnimPlayer;
    /* 0x29C */ u8 unk_0x29C[0x374 - 0x29C];
    /* 0x374 */ void* unk_0x374;
    /* 0x378 */ void* unk_0x378;
    /* 0x37C */ void* unk_0x37C;
} UnkObject_8010D6F0;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D020[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
