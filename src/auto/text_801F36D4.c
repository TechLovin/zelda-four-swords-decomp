/* Functions from 0x801F36D4 to 0x801F37AC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkVec_801F36D4 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec_801F36D4;

typedef struct UnkStruct_801F36D4 {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ UnkVec_801F36D4 unk_0x3C;
    /* 0x048 */ u8 unk_0x48[0xA4 - 0x48];
    /* 0x0A4 */ s32 unk_0xA4;
    /* 0x0A8 */ u8 unk_0xA8[0xC4 - 0xA8];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C8 */ s32 unk_0xC8;
    /* 0x0CC */ u8 unk_0xCC;
    /* 0x0D0 */ s32 unk_0xD0;
    /* 0x0D4 */ u8 unk_0xD4;
    /* 0x0D5 */ u8 unk_0xD5;
    /* 0x0D8 */ s32 unk_0xD8;
    /* 0x0DC */ s32 unk_0xDC;
    /* 0x0E0 */ s32 unk_0xE0;
    /* 0x0E4 */ s32 unk_0xE4;
    /* 0x0E8 */ s32 unk_0xE8;
    /* 0x0EC */ u8 unk_0xEC[0x108 - 0xEC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 unk_0x110;
} UnkStruct_801F36D4;

u8 fn_801F36D4(UnkStruct_801F36D4* self, s32 arg1) {
    BOOL result = FALSE;

    if (self->unk_0xCC == 0 && self->unk_0xC4 == 0) {
        self->unk_0xCC = 1;
        self->unk_0xD0 = arg1;
        result = TRUE;
    }
    return result;
}

u8 fn_801F3708(UnkStruct_801F36D4* __restrict self, const UnkVec_801F36D4* __restrict pos) {
    BOOL result = FALSE;

    if (self->unk_0xC4 != 0) {
        self->unk_0xC4 = 0;
        self->unk_0x3C.x = pos->x;
        self->unk_0x3C.y = pos->y;
        self->unk_0x3C.z = pos->z;
        result = TRUE;
    }
    return result;
}

u8 fn_801F3744(UnkStruct_801F36D4* self, s32 arg1) {
    BOOL result = FALSE;

    if (self->unk_0xC4 == 0) {
        self->unk_0xC4 = 1;
        self->unk_0xC8 = arg1;
        self->unk_0xCC = 0;
        self->unk_0xD0 = -1;
        self->unk_0x110 = arg1;
        result = TRUE;
    }
    return result;
}

void fn_801F3780(UnkStruct_801F36D4* self, s32 arg1) {
    self->unk_0xA4 = arg1;
    self->unk_0xD8 = 0;
    self->unk_0xD5 = 0;
    self->unk_0xE4 = 0;
    self->unk_0xE8 = 0;
    if (self->unk_0x108 > 0) {
        self->unk_0xE0 = 0;
    }
}

