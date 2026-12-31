// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkPos;

typedef struct UnkActor_802D26F8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkPos mPos;
    /* 0x018 */ u8 unk_0x18[0x218];
    /* 0x230 */ void* unk_0x230;
} UnkActor_802D26F8;

extern u8 lbl_804A9428[]; /* vtable */
extern UnkPos lbl_804C0EA0;
extern s32 lbl_8053AB68;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
void fn_801EE434(void* arg0);
void dtor_801F593C(void* self, s16 shouldDelete); /* base destructor */
void dtor_80084580(void* ptr); /* operator delete */

