/* Functions from 0x8020B500 to 0x8020B558, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8020B500 {
    u8 pad_0x00[0x60];
    f32 unk_0x60;
    f32 unk_0x64;
    f32 unk_0x68;
    f32 unk_0x6C;
    f32 unk_0x70;
    f32 unk_0x74;
    f32 unk_0x78;
    f32 unk_0x7C;
    u8 pad_0x80[0x248 - 0x80];
    s32 unk_0x248;
    s32 unk_0x24C;
} UnkStruct_8020B500;

extern const f32 lbl_8053F9C8;
extern const f32 lbl_8053F9CC;

void fn_8020B500(UnkStruct_8020B500* self) {
    if (self->unk_0x248 == 0) {
        self->unk_0x60 = lbl_8053F9C8;
        self->unk_0x64 = lbl_8053F9C8;
        self->unk_0x68 = lbl_8053F9CC;
        self->unk_0x6C = lbl_8053F9CC;
        self->unk_0x70 = self->unk_0x60;
        self->unk_0x74 = self->unk_0x64;
        self->unk_0x78 = self->unk_0x68;
        self->unk_0x7C = self->unk_0x6C;
        self->unk_0x24C = 0;
        self->unk_0x248 = 1;
    }
}
