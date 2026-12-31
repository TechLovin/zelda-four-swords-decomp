// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} J3DFrameCtrl;

typedef struct AnimPlayer_80115430 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80115430;

/* Constructed by fn_80115590 */
typedef struct UnkObject_80115430 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x264 - 0x004];
    /* 0x264 */ AnimPlayer_80115430 unk_0x264;
    /* 0x29C */ void* unk_0x29C;
    /* 0x2A0 */ void* unk_0x2A0;
    /* 0x2A4 */ void* unk_0x2A4;
    /* 0x2A8 */ void* unk_0x2A8[7];
    /* 0x2C4 */ void* unk_0x2C4[3];
    /* 0x2D0 */ void* unk_0x2D0[5];
    /* 0x2E4 */ void* unk_0x2E4;
    /* 0x2E8 */ void* unk_0x2E8[2];
} UnkObject_80115430;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D83C[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);
