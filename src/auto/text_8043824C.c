/* Functions from 0x8043824C to 0x80438284, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8043824C {
    /* 0x000 */ u8 unk_0x000[0x11E];
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x110];
    /* 0x230 */ s32 unk_0x230[4];
    /* 0x240 */ u8 unk_0x240[4];
} UnkStruct_8043824C;

void fn_8043824C(UnkStruct_8043824C* self) {
    int i;

    for (i = 0; i < 4; i++) {
        self->unk_0x230[i] = 0;
        self->unk_0x240[i] = 0xFF;
    }
    self->unk_0x11E = 1;
    self->unk_0x11F = 1;
}
