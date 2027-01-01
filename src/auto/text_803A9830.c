// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class J2DScreen;

/* JUtility::TColor */
struct JUTColor {
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct J2DAnmBase {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4[0x2];
    /* 0x6 */ s16 mFrameMax;
    /* 0x8 */ f32 mFrame;
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
};

struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DScreen* mScreens[3];
    /* 0x010 */ u8 unk_0x010[0x24 - 0x10];
    /* 0x024 */ J2DAnmBase* mAnims[3];
    /* 0x030 */ u8 unk_0x030[0x1B8 - 0x30];
    /* 0x1B8 */ JPABaseEmitter* mEmitters[4];
    /* 0x1C8 */ u8 unk_0x1C8[0x440 - 0x1C8];
    /* 0x440 */ s32 unk_0x440; // timer
    /* 0x444 */ u8 unk_0x444[0x44C - 0x444];
    /* 0x44C */ s32 mFrame;
    /* 0x450 */ s32 unk_0x450; // index of the screen in use
    /* 0x454 */ u8 unk_0x454[0x4C0 - 0x454];
    /* 0x4C0 */ u8 unk_0x4C0; // state
    /* 0x4C1 */ u8 unk_0x4C1; // step of state 2
    /* 0x4C2 */ u8 unk_0x4C2; // fades between 0 and 0xFF
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24D];
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E[0x106];
}; // size 0x354

struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C;
    /* 0x235D */ u8 unk_0x235D;
    /* 0x235E */ u8 unk_0x235E;
    /* 0x235F */ u8 unk_0x235F;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
};

struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x1D];
    /* 0x1D */ u8 unk_0x1D;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD68* lbl_8053AD68;

void fn_80128C58(u8 arg0);
void fn_8013A884(const JUTColor* color);
void fn_8009DB58(J2DScreen* self);
void fn_803AA8F8(UnkStruct_8053ADA0* self);
void fn_803AA1F8(UnkStruct_8053ADA0* self);
void fn_803A9AB8(UnkStruct_8053ADA0* self);
}

extern "C" void fn_803A9830(UnkStruct_8053ADA0* self) {
    switch (self->unk_0x4C0) {
        case 0:
            self->unk_0x440--;
            if (self->unk_0x440 == 0) {
                self->unk_0x4C0 = 1;
            }
            break;
        case 1:
            self->unk_0x4C2 += 2;
            if (self->unk_0x4C2 >= 0xFE) {
                self->unk_0x4C2 = 0xFF;
                self->unk_0x4C0 = 2;
                self->unk_0x4C1 = 1;
                lbl_8053AB10->unk_0x20->unk_0x235C = 0;
                lbl_8053AB10->unk_0x20->unk_0x235D = 0;
                lbl_8053AB10->unk_0x20->unk_0x235E = 0;
                lbl_8053AB10->unk_0x20->unk_0x235F = 0;
                fn_80128C58(0xFF);
                JUTColor color(0xFFFFFF00);
                fn_8013A884(&color);
            }
            break;
        case 2:
            fn_803AA8F8(self);
            break;
        case 3:
            fn_803AA1F8(self);
            break;
        case 4:
            fn_803A9AB8(self);
            break;
        case 6:
            if (self->unk_0x4C2 >= 0xF5) {
                self->unk_0x4C2 = 0xFF;
                if (lbl_80529DEC.unk_0x24D == 1) {
                    self->unk_0x4C0 = 5;
                    for (s32 i = 0; i < 4; i++) {
                        JPABaseEmitter* emitter = self->mEmitters[i];
                        if (emitter != 0) {
                            emitter->mFlags |= 1;
                            emitter->unk_0x24 = 1;
                            self->mEmitters[i] = 0;
                        }
                    }
                } else {
                    self->unk_0x4C0 = 9;
                }
            } else {
                self->unk_0x4C2 += 10;
            }
            break;
        case 5:
            if (self->unk_0x4C2 <= 10) {
                self->unk_0x4C2 = 0;
                lbl_8053AD68->unk_0x1D = 1;
            } else {
                self->unk_0x4C2 -= 10;
            }
            break;
    }

    self->mFrame++;
    if (self->mFrame >= self->mAnims[self->unk_0x450]->mFrameMax) {
        self->mFrame = 0;
    }
    self->mAnims[self->unk_0x450]->mFrame = self->mFrame;
    fn_8009DB58(self->mScreens[self->unk_0x450]);
}
