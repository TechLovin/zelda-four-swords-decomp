/* Functions from 0x803613D0 to 0x80361424, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_803613D0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_803613D0;

typedef struct UnkStruct_803613D0 {
    /* 0x000 */ u8 unk_0x0[0x2B4];
    /* 0x2B4 */ UnkChild_803613D0* unk_0x2B4;
    /* 0x2B8 */ UnkChild_803613D0* unk_0x2B8;
} UnkStruct_803613D0;

void fn_803613D0(UnkStruct_803613D0* self) {
    UnkChild_803613D0* child;

    child = self->unk_0x2B4;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x2B4 = NULL;
    }
    child = self->unk_0x2B8;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        self->unk_0x2B8 = NULL;
    }
}
