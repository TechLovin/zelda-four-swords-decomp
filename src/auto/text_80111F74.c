// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} J3DFrameCtrl;

typedef struct AnimPlayer_80111F74 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80111F74;

typedef struct UnkActor_80111F74 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2F4 - 0x004];
    /* 0x2F4 */ AnimPlayer_80111F74 unk_0x2F4;
    /* 0x32C */ AnimPlayer_80111F74 unk_0x32C;
    /* 0x364 */ void* unk_0x364;
    /* 0x368 */ void* unk_0x368;
    /* 0x36C */ void* unk_0x36C;
    /* 0x370 */ void* unk_0x370[4];
    /* 0x380 */ void* unk_0x380[2];
} UnkActor_80111F74;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D208[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

