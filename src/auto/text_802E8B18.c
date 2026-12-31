// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The actor destroyed by fn_802E8A64. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ void* unk_0x230;
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
    /* 0x240 */ void* unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254[4];
    /* 0x264 */ s32 unk_0x264[4];
} UnkActor;

void* fn_802D6A9C(void);
u8 fn_802D75BC(void* self, s32 index);

void fn_802E8B18(UnkActor* self) {
    s32 i;

    self->unk_0x248 = self->unk_0x090 & 7;
    self->unk_0x24C = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x264[i] = 0;
        self->unk_0x254[i] = 0;
    }
    self->unk_0x230 = NULL;
    self->unk_0x234 = NULL;
    self->unk_0x238 = NULL;
    self->unk_0x23C = NULL;
    self->unk_0x240 = NULL;
    if (!fn_802D75BC(fn_802D6A9C(), self->unk_0x16C)) {
        self->unk_0x244 = 0;
    } else if (self->unk_0x248 == 0 || self->unk_0x248 == 3) {
        self->unk_0x244 = 1;
        self->unk_0x24C = 20;
    } else {
        self->unk_0x11C = 0;
    }
}
