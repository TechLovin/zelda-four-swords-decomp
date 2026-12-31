// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class UnkActor {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);

    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 pad_0x008[0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ u8 pad_0x23C[0x4];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 pad_0x241[0x3];
    /* 0x244 */ u32 unk_0x244;
};

struct UnkScene {
    u32 getUnk6748(s32 layer) { return unk_0x6748[layer < 8 ? 0 : layer - 7]; }

    /* 0x0000 */ u8 pad_0x0000[0x6748];
    /* 0x6748 */ u32 unk_0x6748[8];
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 pad_0x00[0x58];
    /* 0x58 */ u32 unk_0x58;
};

extern "C" {
extern void* lbl_8053AAF8;
extern UnkStruct_8053AF80* lbl_8053AF80;

UnkScene* fn_802D6A9C(void);
void fn_80138B7C(void* arg0);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802ABCD8(UnkActor* self) {
    u32 count = 0;

    if (self->unk_0x234 == 0) {
        for (s32 i = 0; i < 8; i++) {
            count += fn_802D6A9C()->unk_0x6748[i];
        }
    } else {
        s32 layer = self->unk_0x004;
        count = fn_802D6A9C()->getUnk6748(layer);
    }

    if (count >= self->unk_0x238) {
        self->unkVirtual_0x30(0xFF, 1);
        if (self->unk_0x244 != lbl_8053AF80->unk_0x58 && self->unk_0x240 == 0) {
            fn_80138B7C(lbl_8053AAF8);
        }
        self->unk_0x11C = 0;
    }
}
#pragma cplusplus reset
