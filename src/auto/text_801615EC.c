/* Functions from 0x801615EC to 0x80161638, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_801615EC {
    u8 pad_0x0[0xA4];
    f32 unk_0xA4;
    f32 unk_0xA8;
    f32 unk_0xAC;
} UnkChild_801615EC;

typedef struct UnkStruct_801615EC {
    u8 pad_0x0[0xC];
    f32 unk_0xC;
    f32 unk_0x10;
    f32 unk_0x14;
    u8 pad_0x18[0x290 - 0x18];
    UnkChild_801615EC* unk_0x290;
    UnkChild_801615EC* unk_0x294;
} UnkStruct_801615EC;

void fn_801615EC(UnkStruct_801615EC* self) {
    UnkChild_801615EC* child;

    child = self->unk_0x290;
    if (child != NULL) {
        child->unk_0xA4 = self->unk_0xC;
        child->unk_0xA8 = self->unk_0x10;
        child->unk_0xAC = self->unk_0x14;
    }
    child = self->unk_0x294;
    if (child != NULL) {
        child->unk_0xA4 = self->unk_0xC;
        child->unk_0xA8 = self->unk_0x10;
        child->unk_0xAC = self->unk_0x14;
    }
}
