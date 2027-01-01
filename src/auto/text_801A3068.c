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

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060[4];
    /* 0x070 */ f32 unk_0x070[4];
    /* 0x080 */ f32 unk_0x080[4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248; /* 0-3, column of lbl_804A2B90 */
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
    /* 0x271 */ u8 unk_0x271[0x274 - 0x271];
    /* 0x274 */ s32 mType; /* 0-2 */
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C[4];
    /* 0x28C */ s32 unk_0x28C[4];
    /* 0x29C */ s32 unk_0x29C[4];
    /* 0x2AC */ s32 unk_0x2AC[4];
    /* 0x2BC */ u8 unk_0x2BC[4];
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8[20];
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ f32 unk_0x324;
    /* 0x328 */ f32 unk_0x328;
    /* 0x32C */ f32 unk_0x32C;
    /* 0x330 */ f32 unk_0x330;
    /* 0x334 */ f32 unk_0x334;
    /* 0x338 */ f32 unk_0x338;
    /* 0x33C */ f32 unk_0x33C;
    /* 0x340 */ f32 unk_0x340;
    /* 0x344 */ s32 unk_0x344[4];
};

extern "C" {
extern s32 lbl_804A2B90[]; /* 4 per direction */
extern f32 lbl_8053A0F8;
extern s32 lbl_8053ABC0;
extern u8 lbl_8053ABC4;
extern u8 lbl_8053ABC5;
extern const f32 lbl_8053E4F0; /* 0.0f */
extern const f32 lbl_8053E4F8;
extern const f32 lbl_8053E4FC;
extern const f32 lbl_8053E504;
extern const f32 lbl_8053E53C;
extern const f32 lbl_8053E554;
extern const f32 lbl_8053E594; /* 255.0f */
extern const f32 lbl_8053E598;
extern const f32 lbl_8053E59C;
extern const f32 lbl_8053E5A0;
extern const f32 lbl_8053E5A4;
extern const f32 lbl_8053E5A8;
extern const f32 lbl_8053E5AC;

void fn_801A3068(UnkActor* self);
}

void fn_801A3068(UnkActor* self) {
    s32 i;

    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i + 4] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i + 8] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i + 12] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i + 16] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x28C[i] = 0;
        self->unk_0x27C[i] = -1;
        self->unk_0x29C[i] = 0;
        self->unk_0x2AC[i] = 0;
        self->unk_0x2BC[i] = 0;
        self->unk_0x344[i] = 0;
    }
    self->unk_0x31C = 0;
    self->unk_0x2C4 = -1;
    self->unk_0x318 = 0;
    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
    self->unk_0x33C = lbl_8053E4F0;
    self->unk_0x324 = lbl_8053E4FC;
    self->unk_0x328 = lbl_8053E4FC;
    self->unk_0x32C = lbl_8053E4FC;
    self->unk_0x330 = lbl_8053E4FC;
    self->unk_0x334 = lbl_8053E4FC;
    self->unk_0x338 = lbl_8053E4FC;
    self->unk_0x340 = lbl_8053E594;
    self->unk_0x278 = -1;
    self->unk_0x2C0 = 0;
    self->unk_0x320 = -1;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->mType = self->mParams & 0xF;

    switch (self->mType) {
        case 0:
            if (self->unk_0x238 == 0) {
                s32 index = self->mDirection * 4;

                self->unk_0x264 = lbl_804A2B90[index + self->unk_0x248];
                if ((self->unk_0x248 & 1) == 0) {
                    self->unk_0x238 = 12;
                } else {
                    self->unk_0x238 = 10;
                }
                self->unk_0x248++;
                self->unk_0x248 &= 3;
            }
            self->unk_0x0B0 = 0x0A040004;
            self->unk_0x060[0] = lbl_8053E598;
            self->unk_0x060[1] = lbl_8053E59C;
            self->unk_0x060[2] = lbl_8053E5A0;
            self->unk_0x060[3] = lbl_8053E5A4;
            self->unk_0x070[0] = lbl_8053E5A8;
            self->unk_0x070[1] = lbl_8053E554;
            self->unk_0x070[2] = lbl_8053E5AC;
            self->unk_0x070[3] = lbl_8053E53C;
            self->mDirection = 2;
            lbl_8053ABC0 = 0;
            lbl_8053ABC5 = 0;
            lbl_8053ABC4 = 0;
            lbl_8053A0F8 = lbl_8053E4F8;
            if (self->unkVirtual_0x34()) {
                self->mState = 11;
            } else {
                self->mState = 0;
            }
            break;
        case 1:
            self->unk_0x108 = 10000;
            self->unk_0x060[0] = lbl_8053E554;
            self->unk_0x060[1] = lbl_8053E554;
            self->unk_0x060[2] = lbl_8053E53C;
            self->unk_0x060[3] = lbl_8053E53C;
            self->unk_0x080[0] = lbl_8053E504;
            self->unk_0x080[1] = lbl_8053E504;
            self->unk_0x080[2] = lbl_8053E4F8;
            self->unk_0x080[3] = lbl_8053E4F8;
            self->mState = 14;
            break;
        case 2:
            self->unk_0x108 = 10000;
            self->unk_0x060[0] = lbl_8053E554;
            self->unk_0x060[1] = lbl_8053E554;
            self->unk_0x060[2] = lbl_8053E53C;
            self->unk_0x060[3] = lbl_8053E53C;
            self->unk_0x080[0] = lbl_8053E504;
            self->unk_0x080[1] = lbl_8053E504;
            self->unk_0x080[2] = lbl_8053E4F8;
            self->unk_0x080[3] = lbl_8053E4F8;
            self->mState = 18;
            break;
    }
}
