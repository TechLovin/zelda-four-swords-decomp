/* Functions from 0x802EF76C to 0x802EF80C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_802EF76C {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x24C - 0x234];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
} UnkActor_802EF76C;

void fn_802EF76C(UnkActor_802EF76C* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    self->unk_0x230 = arg6;
    if (arg6 == 0) {
        self->unk_0x25C = arg1;
        self->unk_0x260 = arg2;
        self->unk_0x264 = arg3;
        self->unk_0x258 = arg4;
        self->unk_0x26C = arg5;
        self->unk_0x270 = (self->unk_0x25C - self->unk_0x24C) / 4;
        self->unk_0x274 = (self->unk_0x260 - self->unk_0x250) / 4;
        self->unk_0x278 = (self->unk_0x264 - self->unk_0x254) / 4;
        if (self->unk_0x268 < self->unk_0x26C) {
            self->unk_0x230 = 1;
        }
    } else {
        self->unk_0x24C = arg1;
        self->unk_0x250 = arg2;
        self->unk_0x254 = arg3;
        self->unk_0x258 = arg4;
        self->unk_0x268 = arg5;
    }
}

void fn_802EF808(void) {

}
