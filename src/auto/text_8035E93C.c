/* Functions from 0x8035E93C to 0x8035E9A0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8035E93C {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x108];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x127];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_8035E93C;

extern const f32 lbl_805429A8; /* 1966.0f */
extern const f32 lbl_805429AC;

void fn_8035E93C(UnkStruct_8035E93C* self) {
    if (self->unk_0x010 < lbl_805429A8) {
        if (self->unk_0x244 == 0) {
            self->unk_0x244 = 6;
            self->unk_0x248++;
            if (self->unk_0x248 >= 8) {
                self->unk_0x248 = 0;
            }
        }
        self->unk_0x010 += lbl_805429AC;
    } else {
        self->unk_0x11C = 0;
    }
}
