/* Functions from 0x801675E0 to 0x801676A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkLinkedActor_801675E0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkLinkedActor_801675E0;

typedef struct UnkActor_801675E0 {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x20];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x54];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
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
    /* 0x26C */ UnkLinkedActor_801675E0* unk_0x26C;
} UnkActor_801675E0;

extern const f32 lbl_8053D7F8;
extern const f32 lbl_8053D7FC;
extern const f32 lbl_8053D81C;
extern const f32 lbl_8053D824;
extern const f32 lbl_8053D838;

void fn_801675E0(UnkActor_801675E0* self) {
    self->unk_0x60 = lbl_8053D838;
    self->unk_0x64 = lbl_8053D838;
    self->unk_0x68 = lbl_8053D81C;
    self->unk_0x6C = lbl_8053D81C;
    self->unk_0x80 = lbl_8053D838;
    self->unk_0x84 = lbl_8053D838;
    self->unk_0x88 = lbl_8053D81C;
    self->unk_0x8C = lbl_8053D81C;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x108 = 4;
    self->unk_0x250 = 0;
    self->unk_0x25C = lbl_8053D7F8;
    self->unk_0x258 = lbl_8053D7FC;
    self->unk_0x260 = lbl_8053D7F8;
    self->unk_0x264 = lbl_8053D7F8;
    self->unk_0x268 = lbl_8053D7F8;
    self->unk_0x3C = lbl_8053D7F8;
    self->unk_0x40 = lbl_8053D7F8;
    self->unk_0x44 = lbl_8053D7F8;
    self->unk_0x254 = lbl_8053D824;
    self->unk_0x26C = NULL;
    self->unk_0xB0 = 0x11101;
    self->unk_0x230 = 0;
}

void fn_8016767C(UnkActor_801675E0* self) {
    UnkLinkedActor_801675E0* linked = self->unk_0x26C;

    if (linked != NULL) {
        linked->unk_0xF4 |= 1;
        linked->unk_0x24 = 1;
        self->unk_0x26C = NULL;
    }
}

