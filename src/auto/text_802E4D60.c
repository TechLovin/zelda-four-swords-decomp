/* Functions from 0x802E4D60 to 0x802E4E6C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_802E4D60 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_802E4D60;

typedef struct UnkStruct_802E4D60 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ UnkChild_802E4D60* unk_0x230[16];
    /* 0x270 */ UnkChild_802E4D60* unk_0x270[16];
    /* 0x2B0 */ UnkChild_802E4D60* unk_0x2B0[16];
} UnkStruct_802E4D60;

static inline void releaseChild(UnkChild_802E4D60** ptr) {
    UnkChild_802E4D60* child = *ptr;

    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        *ptr = NULL;
    }
}

void fn_802E4D60(UnkStruct_802E4D60* self) {
    s32 i;

    for (i = 0; i < 16; i++) {
        releaseChild(&self->unk_0x230[i]);
        releaseChild(&self->unk_0x270[i]);
        releaseChild(&self->unk_0x2B0[i]);
    }
}
