// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x3C - 0x4];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* current animation */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260; /* type, from the parameters */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
};

extern "C" {
extern const f32 lbl_8053E654; /* 0.0f */
extern const f32 lbl_8053E660; /* -8.0f */
extern const f32 lbl_8053E664;
extern const f32 lbl_8053E688; /* -10.0f */
extern const f32 lbl_8053E68C;

void fn_801F3668(UnkActor* self);
void fn_801A7DD4(UnkActor* self);
}

static inline void UnkActor_setAnimation(UnkActor* self, s32 animation) {
    if (self->unk_0x250 != animation) {
        self->unk_0x250 = animation;
        self->unk_0x234 = 0;
        self->unk_0x240 = 0;
    }
}

void fn_801A7DD4(UnkActor* self) {
    self->unk_0x60 = lbl_8053E660;
    self->unk_0x64 = lbl_8053E660;
    self->unk_0x68 = lbl_8053E664;
    self->unk_0x6C = lbl_8053E664;
    self->unk_0x70 = lbl_8053E688;
    self->unk_0x74 = lbl_8053E688;
    self->unk_0x78 = lbl_8053E68C;
    self->unk_0x7C = lbl_8053E68C;
    self->unk_0x80 = lbl_8053E660;
    self->unk_0x84 = lbl_8053E660;
    self->unk_0x88 = lbl_8053E664;
    self->unk_0x8C = lbl_8053E664;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x254 = 2;
    self->unk_0x258 = -1;
    self->unk_0x25C = 0;
    self->unk_0x26C = -1;
    self->unk_0x270 = -1;
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_8053E654;
    self->unk_0x264 = -1;
    self->unk_0x268 = -1;
    self->unk_0x250 = 0;
    UnkActor_setAnimation(self, 0);
    self->unk_0x260 = self->mParams & 0xF;

    if (self->unkVirtual_0x34()) {
        fn_801F3668(self);
        return;
    }

    switch (self->unk_0x260) {
        case 1:
            UnkActor_setAnimation(self, 1);
            self->unk_0x254 = self->unk_0x240 + 12;
            /* fallthrough */
        case 0:
            if (self->unkVirtual_0x34()) {
                self->unk_0x230 = 10;
            } else {
                self->unk_0x230 = 0;
            }
            break;
        case 2:
            self->unk_0x230 = 13;
            break;
    }
}
