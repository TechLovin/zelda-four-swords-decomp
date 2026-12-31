// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 unk_0x90;
} UnkActor;

extern const u32 lbl_8046CA98[4];
extern const u32 lbl_8046CAA8[4];

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* scene, s32 bit);

void fn_802B33B0(UnkActor* self) {
    u32 bits;
    s32 count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        bits = self->unk_0x90 & lbl_8046CA98[i];

        if (bits != 0 && fn_802D800C(fn_802D6A9C(), bits >> lbl_8046CAA8[i])) {
            count++;
        }
    }

    if (count != 0) {
        fn_801F0E34(self, 0x30024, 0);
    }
}
