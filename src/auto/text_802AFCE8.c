// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

/* same actor as in text_802AFA70.c (draw) and text_802B0194.c (init) */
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f mBox; // relative to unk_0x234
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 unk_0x230; // step of mState
    /* 0x234 */ Vec3f unk_0x234;
    /* 0x240 */ s32 mDirection; // also the animation frame
    /* 0x244 */ s32 mState;
    /* 0x248 */ s32 unk_0x248; // 1: no message when it appears
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 mIsVisible;
    /* 0x254 */ s32 mAlpha;
    /* 0x258 */ s32 unk_0x258; // 0: alpha rises, 1: alpha falls
    /* 0x25C */ s32 unk_0x25C;
};

struct UnkCamera;
struct UnkClass_8053AED0;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
};

extern "C" {
extern const s32 lbl_80540968[2]; // { 4, -4 }, alpha steps
extern const f32 lbl_80540974;    // 0.0f
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0;

void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); // index of the player in the box, or -1
u8 fn_8030C210(UnkCamera* self, Vec3f* pos);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);
void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void UnkActor_getBox(const UnkActor* self, Box2f* box) {
    Box2f_setMoved(box, &self->mBox, self->unk_0x234.x, self->unk_0x234.y);
}

static inline void showAt(const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    fn_8043E7CC(lbl_8053AED0, &copy);
}

static inline void UnkActor_appear(UnkActor* self) {
    self->mIsVisible = 1;
    self->mAlpha = 20;
    self->unk_0x258 = 0;
    fn_801F0E34(self, 0x30025, 0);
    self->unk_0x230 = 1;
    if (self->unk_0x248 == 0) {
        fn_8043D67C(lbl_8053AED0, 0x199, 0, 0);
    }
}

static inline void UnkActor_disappear(UnkActor* self) {
    self->mIsVisible = 0;
    self->unk_0x25C = 0;
    self->unk_0x230 = 0;
}

static inline void UnkActor_updateAlpha(UnkActor* self) {
    if (self->unk_0x258 == 0) {
        if (self->mAlpha >= 200) {
            self->mAlpha = 200;
            self->unk_0x258 = 1;
        }
    } else if (self->mAlpha <= 40) {
        self->mAlpha = 40;
        self->unk_0x258 = 0;
        fn_801F0E34(self, 0x30025, 0);
    }
}

extern "C" void fn_802AFCE8(UnkActor* self) {
    Box2f box;
    s32 player;

    UnkActor_getBox(self, &box);
    player = fn_8023AF14(&box, self->mLayer, lbl_80540974, 0);

    switch (self->mState) {
        case 0:
            self->mTimer--;
            if (self->mTimer == 0) {
                self->mTimer = 8;
                self->mIsVisible = (self->mIsVisible + 1) & 3;
            }
            break;
        case 1:
            switch (self->unk_0x230) {
                case 0:
                    if (self->unkVirtual_0x34()) {
                        UnkActor_appear(self);
                    } else if (player >= 0) {
                        self->unk_0x25C = 1;
                        self->unkVirtual_0x30(0xFF, 1);
                    }
                    break;
                case 1: {
                    Vec3f pos;

                    self->mAlpha += lbl_80540968[self->unk_0x258];
                    fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
                    Vec3f_copy(&pos, &self->mPos);
                    showAt(&pos);
                    if (self->unkVirtual_0x34()) {
                        UnkActor_updateAlpha(self);
                        if (player < 0) {
                            if (self->unk_0x25C != 0) {
                                self->unkVirtual_0x30(0xFF, 0);
                            }
                            self->unk_0x25C = 0;
                        } else {
                            self->unk_0x25C = 1;
                            self->unkVirtual_0x30(0xFF, 1);
                        }
                    } else {
                        UnkActor_disappear(self);
                    }
                    break;
                }
            }
            break;
        case 2:
            switch (self->unk_0x230) {
                case 0:
                    if (player >= 0) {
                        self->unk_0x230 = 1;
                        fn_801F0D20(self, 6);
                    }
                    break;
                case 1:
                    if (player < 0) {
                        self->unk_0x230 = 0;
                    }
                    break;
            }
            break;
        case 3:
            switch (self->unk_0x230) {
                case 0:
                    if (self->unkVirtual_0x34()) {
                        UnkActor_appear(self);
                    }
                    break;
                case 1: {
                    Vec3f pos;

                    self->mAlpha += lbl_80540968[self->unk_0x258];
                    fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
                    Vec3f_copy(&pos, &self->mPos);
                    showAt(&pos);
                    if (self->unkVirtual_0x34()) {
                        UnkActor_updateAlpha(self);
                    } else {
                        UnkActor_disappear(self);
                    }
                    break;
                }
            }
            break;
    }
}
