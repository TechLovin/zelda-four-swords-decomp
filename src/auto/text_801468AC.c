// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor_801468AC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x10 - 0x8];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x018[0x40 - 0x18];
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
} UnkActor_801468AC;

extern const f32 lbl_8053D050;
extern const f32 lbl_8053D060;
extern const f32 lbl_8053D064;
extern const f32 lbl_8053D068;
extern const f32 lbl_8053D06C;
extern const f32 lbl_8053D070;
extern const f32 lbl_8053D074;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void setState(UnkActor_801468AC* self, s32 state) {
    self->unk_0x230 = state;
}

/* 0x234, 0x238 and 0x23C are three timers */
static inline void setTimer(UnkActor_801468AC* self, s32 index, s32 time) {
    (&self->unk_0x234)[index] = time;
}

UnkScene* fn_802D6A9C(void);

void fn_801468AC(UnkActor_801468AC* self) {
    self->unk_0x60 = lbl_8053D064;
    self->unk_0x64 = lbl_8053D064;
    self->unk_0x68 = lbl_8053D068;
    self->unk_0x6C = lbl_8053D068;
    self->unk_0x80 = lbl_8053D06C;
    self->unk_0x84 = lbl_8053D06C;
    self->unk_0x88 = lbl_8053D060;
    self->unk_0x8C = lbl_8053D060;
    self->unk_0x238 = 0;
    self->unk_0x234 = 0x3FF;
    self->unk_0x240 = self->unk_0x90 & 3;
    self->unk_0xB0 = 0x21000;
    if (self->unk_0x240 != 1) {
        s32 layer;

        self->unk_0x44 = lbl_8053D070;
        setState(self, 0);
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            self->unk_0x10 -= self->unk_0x14;
            self->unk_0x14 = lbl_8053D050;
            self->unk_0x44 = lbl_8053D050;
            self->unk_0x40 = lbl_8053D074;
            setState(self, 2);
        }
    } else {
        setState(self, 4);
    }
}
