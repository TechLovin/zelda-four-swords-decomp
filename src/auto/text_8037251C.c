// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    UnkBox(const UnkBox& other) {
        min.x = other.min.x;
        min.y = other.min.y;
        max.x = other.max.x;
        max.y = other.max.y;
    }

    void move(const f32& x, const f32& y) {
        min.x += x;
        min.y += y;
        max.x += x;
        max.y += y;
    }

    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

// same object as in text_8036FB60.c
struct UnkActor {
    typedef void (UnkActor::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238; // counter
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 unk_0x240; // counter
    /* 0x244 */ u8 unk_0x244[0x264 - 0x244];
    /* 0x264 */ Vec3f mPlayerPos[4];
    /* 0x294 */ Vec3f unk_0x294[4]; // positions
    /* 0x2C4 */ u8 unk_0x2C4[0x324 - 0x2C4];
    /* 0x324 */ Vec3f unk_0x324;
    /* 0x330 */ s32 unk_0x330[4]; // counters
    /* 0x340 */ u8 unk_0x340[0x360 - 0x340];
    /* 0x360 */ s32 unk_0x360; // frame counter of 0x364
    /* 0x364 */ s32 unk_0x364; // animation frame, 0..3
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ s32 unk_0x36C; // frame counter of 0x370
    /* 0x370 */ s32 unk_0x370; // animation frame, 0..1
    /* 0x374 */ u8 unk_0x374[0x39C - 0x374];
    /* 0x39C */ s32 unk_0x39C; // player index
    /* 0x3A0 */ u8 unk_0x3A0[0x3AC - 0x3A0];
    /* 0x3AC */ s32 unk_0x3AC; // counter
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
};

extern "C" {
extern UnkActor::StateFunc lbl_804AE420[12];
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022EA0C(s32 player);
void fn_80239914(UnkBox* box, s32 layer, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8036FB60(UnkActor* self);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8037251C(UnkActor* self) {
    if (self->unk_0x238 != 0) {
        self->unk_0x238--;
    }

    self->unk_0x39C = fn_8022EA0C(0);
    for (s32 i = 0; i < 4; i++) {
        self->mPlayerPos[i].copy(*fn_8023E724(i));
    }

    if (lbl_8053AAF8->unk_0x7E) {
        fn_8036FB60(self);
        return;
    }

    if (self->unk_0x240 != 0) {
        self->unk_0x240--;
    }
    if (self->unk_0x3AC != 0) {
        self->unk_0x3AC--;
    }

    if (self->unk_0x360 != 0) {
        self->unk_0x360--;
    }
    if (self->unk_0x360 == 0) {
        self->unk_0x360 = 8;
        self->unk_0x364++;
        if (self->unk_0x364 >= 4) {
            self->unk_0x364 = 0;
        }
    }

    if (self->unk_0x36C != 0) {
        self->unk_0x36C--;
    }
    if (self->unk_0x36C == 0) {
        if (self->unk_0x368 == 0x108) {
            self->unk_0x36C = 16;
        } else {
            self->unk_0x36C = 10;
        }
        self->unk_0x370 ^= 1;
    }

    UnkBox box(self->unk_0x060);
    UnkBox baseBox(box);
    for (s32 i = 0; i < 4; i++) {
        if (self->unk_0x330[i] != 0) {
            self->unk_0x330[i]--;
        }
        box.move(self->unk_0x294[i].x, self->unk_0x294[i].y);
        fn_80239914(&box, self->mLayer, self->mId);
        box = baseBox;
    }
    box.move(self->unk_0x324.x, self->unk_0x324.y);
    fn_80239914(&box, self->mLayer, self->mId);
    box = baseBox;

    (self->*lbl_804AE420[self->mState])();
}
#pragma cplusplus reset
