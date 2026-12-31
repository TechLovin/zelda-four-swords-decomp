/* Functions from 0x802771BC to 0x80277220, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_802771C8 {
    /* 0x00 */ u8 pad_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4; // flags
} UnkChild_802771C8;

typedef struct UnkStruct_802771C8 {
    /* 0x0000 */ u8 pad_0x0[0xD5C];
    /* 0x0D5C */ u8 unk_0xD5C;
    /* 0x0D5D */ u8 pad_0xD5D[0x136C - 0xD5D];
    /* 0x136C */ UnkChild_802771C8* unk_0x136C;
    /* 0x1370 */ UnkChild_802771C8* unk_0x1370;
} UnkStruct_802771C8;

void fn_802771BC(u8* arg0) {
    arg0[0x458] = 0;
}

void fn_802771C8(UnkStruct_802771C8* self) {
    UnkChild_802771C8* child;

    self->unk_0xD5C = 0;
    child = self->unk_0x136C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x136C = NULL;
    }
    child = self->unk_0x1370;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x1370 = NULL;
    }
}

