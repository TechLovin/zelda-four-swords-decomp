// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

/* Built by fn_8010D7A0. */
typedef struct UnkObject_8010D7A0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x54 - 0x4];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0xF8 - 0xC0];
    /* 0x0F8 */ s32 unk_0x0F8;
    /* 0x0FC */ u8 unk_0x0FC[0x108 - 0xFC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x1A4 - 0x11C];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x234 - 0x1A8];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x258 - 0x244];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x274 - 0x264];
    /* 0x274 */ u8 anim[0x100]; /* starts with an AnimPlayer */
} UnkObject_8010D7A0;

extern const AnimFrame* lbl_80539EE8[2];
extern const f32 lbl_8053C490; /* 0.0f */
extern const f32 lbl_8053C4A0;
extern const f32 lbl_8053C4A4;
extern const f32 lbl_8053C4BC;
extern const f32 lbl_8053C4F0;
extern const f32 lbl_8053C4F4;

void fn_801F5938(UnkObject_8010D7A0* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
s32 fn_8010C294(UnkObject_8010D7A0* self, u32 state);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void fn_8010D55C(UnkObject_8010D7A0* self) {
    fn_801F5938(self);
    self->unk_0x234 = self->mParams & 0xF;
    switch ((self->mParams >> 4) & 0xF) {
        case 1:
            self->unk_0x260 = lbl_8053C4A4;
            Vec3f_set(&self->mScale, self->unk_0x260, self->unk_0x260, self->unk_0x260);
            break;
    }
    self->unk_0x258 = (self->mParams >> 8) & 0xFF;
    self->unk_0x25C = (self->mParams >> 16) & 0xFF;
    if (self->unk_0x258 > 0 && lbl_8053C4A4 == self->unk_0x260) {
        self->unk_0x060 = lbl_8053C4F0;
        self->unk_0x064 = lbl_8053C4F0;
        self->unk_0x068 = lbl_8053C4A0;
        self->unk_0x06C = lbl_8053C4A0;
    } else {
        self->unk_0x060 = lbl_8053C4F4;
        self->unk_0x064 = lbl_8053C4F4;
        self->unk_0x068 = lbl_8053C4BC;
        self->unk_0x06C = lbl_8053C4BC;
    }
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
    self->unk_0x108 = 1000;
    self->unk_0x0B8 = 1;
    self->unk_0x0F8 = 2;
    self->unk_0x0BC = 3;
    self->unk_0x1A4 = 1;
    self->unk_0x118 = 2;
    self->unk_0x114 = 2;
    self->unk_0x240 = self->unk_0x098;
    self->unk_0x0B0 = 0x0A040304;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539EE8, 2);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C490);
    if (self->unk_0x258 > 0) {
        fn_8010C294(self, 3);
    }
}
