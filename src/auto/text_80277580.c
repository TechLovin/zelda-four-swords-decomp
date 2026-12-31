/* Functions from 0x80277580 to 0x8027761C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_80277580 {
    /* 0x00 */ u8 pad_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_80277580;

typedef struct UnkActor_80277580 {
    /* 0x0000 */ u8 pad_0x0[0x3FA];
    /* 0x03FA */ u8 unk_0x3FA;
    /* 0x03FB */ u8 pad_0x3FB[0x439 - 0x3FB];
    /* 0x0439 */ u8 unk_0x439;
    /* 0x043A */ u8 pad_0x43A[0x458 - 0x43A];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 pad_0x459[0x45C - 0x459];
    /* 0x045C */ s32 unk_0x45C;
    /* 0x0460 */ u8 pad_0x460[0x1248 - 0x460];
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 pad_0x124C[0x137C - 0x124C];
    /* 0x137C */ UnkChild_80277580* unk_0x137C;
    /* 0x1380 */ UnkChild_80277580* unk_0x1380;
} UnkActor_80277580;

void fn_80277580(UnkActor_80277580* self) {
    if (self->unk_0x1248 != 4) {
        self->unk_0x45C = 0;
        self->unk_0x3FA = 7;
    } else if (self->unk_0x439 >= 7) {
        self->unk_0x3FA = 7;
    } else {
        self->unk_0x3FA = self->unk_0x439;
    }
    self->unk_0x458 = 0;
}

void fn_802775C8(UnkActor_80277580* self) {
    UnkChild_80277580* child;

    child = self->unk_0x137C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x137C = NULL;
    }
    child = self->unk_0x1380;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x1380 = NULL;
    }
}

