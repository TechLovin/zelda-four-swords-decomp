/* Functions from 0x8027A178 to 0x8027A1E0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_8027A178 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8027A178;

typedef struct UnkStruct_8027A178 {
    /* 0x0000 */ u8 unk_0x0[0xBB9];
    /* 0x0BB9 */ u8 unk_0xBB9;
    /* 0x0BBA */ u8 unk_0xBBA;
    /* 0x0BBB */ u8 unk_0xBBB[0x19];
    /* 0x0BD4 */ u8 unk_0xBD4;
    /* 0x0BD5 */ u8 unk_0xBD5[0x5EB];
    /* 0x11C0 */ s16 unk_0x11C0;
    /* 0x11C2 */ u8 unk_0x11C2[0x1B2];
    /* 0x1374 */ UnkChild_8027A178* unk_0x1374;
    /* 0x1378 */ UnkChild_8027A178* unk_0x1378;
} UnkStruct_8027A178;

void fn_8027A178(UnkStruct_8027A178* self) {
    UnkChild_8027A178* child;

    child = self->unk_0x1374;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x1374 = NULL;
    }
    child = self->unk_0x1378;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x1378 = NULL;
    }
    self->unk_0x11C0 = 0;
    self->unk_0xBB9 = 0;
    self->unk_0xBD4 = 0;
    self->unk_0xBBA = 0;
}
