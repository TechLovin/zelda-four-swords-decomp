/* Functions from 0x804389C8 to 0x80438A44, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804389C8 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x8A];
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F[0x79];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
} UnkStruct_804389C8;

extern const f32 lbl_80543C20; /* 0.0f */
extern const f32 lbl_80543C2C; /* 0.5f */

void fn_804389C8(UnkStruct_804389C8* self) {
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x250 = self->unk_0x198;
    if (self->unk_0x090 & 0xF) {
        self->unk_0x250 = self->unk_0x090 - 1;
    }
    self->unk_0x24C = 4;
    self->unk_0x254 = self->unk_0x258 = lbl_80543C20;
    self->unk_0x25C = lbl_80543C2C;
    self->unk_0x260 = lbl_80543C2C;
    self->unk_0x264 = lbl_80543C2C;
    self->unk_0x268 = lbl_80543C2C;
    self->unk_0x26C = lbl_80543C2C;
    self->unk_0x270 = lbl_80543C2C;
    self->unk_0x11E = 1;
    self->unk_0x230 = 0;
}
