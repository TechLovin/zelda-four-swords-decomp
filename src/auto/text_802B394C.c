/* Functions from 0x802B394C to 0x802B39E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802B394C {
    /* 0x000 */ u8 unk_0x0[0x240];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x9C];
    /* 0x2E0 */ s32 unk_0x2E0;
    /* 0x2E4 */ s32 unk_0x2E4;
    /* 0x2E8 */ s32 unk_0x2E8;
    /* 0x2EC */ s32 unk_0x2EC;
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 unk_0x2F4;
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ u8 unk_0x2FC[0x14];
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
} UnkStruct_802B394C;

void fn_802B394C(UnkStruct_802B394C* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    self->unk_0x240 = arg6;
    if (arg6 == 9) {
        self->unk_0x2E0 = arg1;
        self->unk_0x2E4 = arg2;
        self->unk_0x2E8 = arg3;
        self->unk_0x2EC = arg4;
        self->unk_0x310 = arg5;
    } else {
        self->unk_0x2F0 = arg1;
        self->unk_0x2F4 = arg2;
        self->unk_0x2F8 = arg3;
        self->unk_0x2EC = arg4;
        self->unk_0x314 = arg5;
        self->unk_0x318 = (self->unk_0x2F0 - self->unk_0x2E0) / 4;
        self->unk_0x31C = (self->unk_0x2F4 - self->unk_0x2E4) / 4;
        self->unk_0x320 = (self->unk_0x2F8 - self->unk_0x2E8) / 4;
        if (self->unk_0x310 < self->unk_0x314) {
            self->unk_0x240 = 12;
        }
    }
}
