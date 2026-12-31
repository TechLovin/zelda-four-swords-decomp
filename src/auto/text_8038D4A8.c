// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkScreen UnkScreen;

typedef struct UnkScreenVtable {
    /* 0x00 */ u8 unk_0x00[0x94];
    /* 0x94 */ void (*unk_0x94)(UnkScreen* self, f32 x, f32 y);
} UnkScreenVtable;

struct UnkScreen {
    /* 0x00 */ UnkScreenVtable* vtable;
};

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x04];
    /* 0x004 */ UnkScreen* unk_0x04;
    /* 0x008 */ u8 unk_0x08[0x68];
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ u8 unk_0x78[0x6C];
    /* 0x0E4 */ u8 unk_0xE4;
    /* 0x0E5 */ u8 unk_0xE5[0x17];
    /* 0x0FC */ s32 unk_0xFC[4];
    /* 0x10C */ u8 unk_0x10C[0x08];
    /* 0x114 */ void* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

void fn_80390E68(void* arg0);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}
