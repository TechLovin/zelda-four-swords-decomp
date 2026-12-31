/* Functions from 0x802ED7D8 to 0x802ED834, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802ED7D8 {
    /* 0x000 */ u8 pad_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x20];
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ u8 unk_0x274;
    /* 0x275 */ u8 unk_0x275;
} UnkStruct_802ED7D8;

extern const f32 lbl_80541400; // 0.0f

void fn_802ED7D8(UnkStruct_802ED7D8* self) {
    self->unk_0x275 = 0xFF;
    self->unk_0x24C++;
}

u8 fn_802ED7F0(UnkStruct_802ED7D8* self, f32 value) {
    if (self->unk_0x24C < 11) {
        return 0;
    }

    if (self->unk_0x274 != 0) {
        self->unk_0x270 = value;
    } else if (lbl_80541400 == value) {
        self->unk_0x274 = 1;
    }

    return self->unk_0x274;
}

