// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
// JGeometry::TBox2<f32>
struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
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

class UnkActor {
public:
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

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x11C - 0x8];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ s32 mState;
    /* 0x23C */ s32 mTimers[3];
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

UnkScene* fn_802D6A9C(void);
void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_8019D2AC(UnkActor* self);
void fn_8019D958(UnkActor* self);
void fn_8019DC5C(UnkActor* self);
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, const TBox2& box) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = box.x0;
        camera->unk_0x80C = box.y0;
        camera->unk_0x810 = box.x1;
        camera->unk_0x814 = box.y1;
        camera->unk_0x7F6 = 0;
    }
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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8019D12C(UnkActor* self) {
    TBox2 box = fn_802D6A9C()->getLayerBox(self->mLayer);
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;

    requestUnk7F8(camera, 5, box);

    switch (self->mState) {
    case 0:
        switch (self->unk_0x230) {
        case 0:
            if (self->unkVirtual_0x34()) {
                fn_801F0D20(self, 0x42);
                fn_8019DC5C(self);
                self->unk_0x11C = 0;
            }
            break;
        }
        break;
    case 1:
        fn_8019D958(self);
        break;
    case 2:
    case 3:
        fn_8019D2AC(self);
        break;
    }

    for (s32 i = 0; i < 3; i++) {
        if (self->mTimers[i] > 0) {
            self->mTimers[i]--;
        }
    }
}
#pragma cplusplus reset
