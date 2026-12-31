/* Functions from 0x803676CC to 0x80367710, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_803676CC {
    /* 0x00 */ u8 unk_0x0[0xF4];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_803676CC;

typedef struct UnkActor_803676CC {
    /* 0x000 */ u8 unk_0x0[0x270];
    /* 0x270 */ UnkChild_803676CC* unk_0x270;
    /* 0x274 */ UnkChild_803676CC* unk_0x274;
} UnkActor_803676CC;

void fn_803676CC(UnkActor_803676CC* self) {
    if (self->unk_0x270 != NULL) {
        self->unk_0x270->unk_0xF4 |= 0x100;
        self->unk_0x270 = NULL;
    }
    if (self->unk_0x274 != NULL) {
        self->unk_0x274->unk_0xF4 |= 0x100;
        self->unk_0x274 = NULL;
    }
}
