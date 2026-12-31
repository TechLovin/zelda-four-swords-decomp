/* Functions from 0x803273E0 to 0x8032742C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_803273E0 {
    /* 0x00 */ u8 unk_0x0[0xA4];
    /* 0xA4 */ f32 unk_0xA4;
    /* 0xA8 */ f32 unk_0xA8;
    /* 0xAC */ f32 unk_0xAC;
} UnkChild_803273E0;

typedef struct UnkStruct_803273E0 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 unk_0xC;
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x264 - 0x18];
    /* 0x264 */ UnkChild_803273E0* unk_0x264;
    /* 0x268 */ UnkChild_803273E0* unk_0x268;
} UnkStruct_803273E0;

void fn_803273E0(UnkStruct_803273E0* self) {
    UnkChild_803273E0* child;

    child = self->unk_0x264;
    if (child != NULL) {
        child->unk_0xA4 = self->unk_0xC;
        child->unk_0xA8 = self->unk_0x10;
        child->unk_0xAC = self->unk_0x14;
    }
    child = self->unk_0x268;
    if (child != NULL) {
        child->unk_0xA4 = self->unk_0xC;
        child->unk_0xA8 = self->unk_0x10;
        child->unk_0xAC = self->unk_0x14;
    }
}
