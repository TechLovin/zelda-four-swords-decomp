/* Functions from 0x8024C448 to 0x8024C4C4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8024C448 {
    /* 0x000 */ u8 pad_0x0[0xD3C];
    /* 0xD3C */ s32 unk_0xD3C;
    /* 0xD40 */ s32 unk_0xD40;
    /* 0xD44 */ s32 unk_0xD44;
    /* 0xD48 */ u8 pad_0xD48[4];
    /* 0xD4C */ u8 unk_0xD4C;
    /* 0xD4D */ u8 unk_0xD4D;
    /* 0xD4E */ u8 pad_0xD4E[2];
    /* 0xD50 */ s32 unk_0xD50;
    /* 0xD54 */ u8 pad_0xD54[0x20];
    /* 0xD74 */ s32 unk_0xD74;
} UnkStruct_8024C448;

BOOL fn_8024C448(UnkStruct_8024C448* self) {
    return self->unk_0xD40 >= 0;
}

u8 fn_8024C458(UnkStruct_8024C448* self) {
    return self->unk_0xD4C;
}

BOOL fn_8024C460(UnkStruct_8024C448* self, s32 arg1) {
    if (self->unk_0xD4C == 0) {
        return TRUE;
    }
    if (self->unk_0xD44 != arg1) {
        return TRUE;
    }
    self->unk_0xD44 = -1;
    self->unk_0xD3C = -1;
    self->unk_0xD4C = 0;
    self->unk_0xD4D = 0;
    if (self->unk_0xD74 < 3) {
        self->unk_0xD74 = 3;
    }
    self->unk_0xD50 = 20;
    return TRUE;
}

