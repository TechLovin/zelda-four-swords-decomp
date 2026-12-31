// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x67A];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ u8 unk_0x7FC[0xC];
    /* 0x808 */ f32 unk_0x808;
    /* 0x80C */ f32 unk_0x80C;
    /* 0x810 */ f32 unk_0x810;
    /* 0x814 */ f32 unk_0x814;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

class UnkClass_8035C3A8 {
public:
    typedef void (UnkClass_8035C3A8::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x8];
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x10];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x8];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x4];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x4];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8035C3A8::StateFunc lbl_804AD400[8];
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = x0;
        camera->unk_0x80C = y0;
        camera->unk_0x810 = x1;
        camera->unk_0x814 = y1;
        camera->unk_0x7F6 = 0;
    }
}

extern "C" void fn_8035C3A8(UnkClass_8035C3A8* self) {
    f32 bottom, top, y, x;

    y = self->unk_0x240;
    bottom = y + self->unk_0x254;
    top = y - self->unk_0x254;
    x = self->unk_0x23C;

    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    requestUnk7F8(lbl_8053AB10->unk_0x24, 5, x, top, x, bottom);

    self->unk_0x274++;
    if (self->unk_0x260 != 0) {
        self->unk_0x260--;
    }
    if (self->unk_0x268 != 0) {
        self->unk_0x268--;
    }
    if (self->unk_0x270 > 0) {
        self->unk_0x270--;
    } else if (self->unk_0x270 == 0) {
        self->unk_0x270 = -1;
        fn_801F0E34(self, 0x30086, 0);
    }
    (self->*lbl_804AD400[self->mState])();
}

#pragma exceptions reset
#pragma cplusplus reset
