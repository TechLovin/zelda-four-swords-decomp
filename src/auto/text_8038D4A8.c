// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

#pragma cplusplus on
class UnkScreen {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94(f32 x, f32 y);
};

struct UnkStruct_8053AD78 {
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
};

extern "C" UnkStruct_8053AAF8* lbl_8053AAF8;
extern "C" UnkStruct_8053AD78* lbl_8053AD78;

extern "C" void fn_80390E68(void* arg0);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

extern "C" void fn_8038D4A8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_8053AD78->unk_0xFC[i] != -1 && isPlayerBitSet(lbl_8053AD78->unk_0xFC[i]) == 1) {
            fn_80390E68(lbl_8053AD78->unk_0x114[lbl_8053AD78->unk_0xFC[i]]);
        }
    }
    if (lbl_8053AD78->unk_0xE4) {
        lbl_8053AD78->unk_0x04->unkVirtual_0x94(lbl_8053AD78->unk_0x70, lbl_8053AD78->unk_0x74);
    }
}
#pragma cplusplus reset
