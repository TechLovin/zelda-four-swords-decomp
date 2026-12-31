/* Functions from 0x8020AE2C to 0x8020AE50, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkStruct_8020AE2C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec2f unk_0x00C;
    /* 0x014 */ u8 unk_0x014[0x10];
    /* 0x024 */ Vec2f unk_0x024;
    /* 0x02C */ u8 unk_0x02C[0x294];
    /* 0x2C0 */ Vec2f unk_0x2C0;
} UnkStruct_8020AE2C;

void fn_8020AE2C(UnkStruct_8020AE2C* self) {
    f32 x = self->unk_0x024.x - self->unk_0x00C.x;
    f32 y = self->unk_0x024.y - self->unk_0x00C.y;

    self->unk_0x2C0.x = x;
    self->unk_0x2C0.y = y;
}
