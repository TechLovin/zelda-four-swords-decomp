// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) : x(newX), y(newY), z(newZ) {}

    Vec3f& operator=(const Vec3f& other) {
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* same actor as in text_8032B7C0.c */
class UnkActor_8032B0A4 {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);

    const Vec3f& getPos() const { return mPos; }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094; /* kind */
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x268 - 0x250];
    /* 0x268 */ s32 unk_0x268; /* params of the item */
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24; /* camera */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80541D88; /* 0.0f */
extern const f32 lbl_80541DA0; /* 2.0f */
extern const f32 lbl_80541DB0; /* -2.0f */
extern const f32 lbl_80541DB8;
extern const f32 lbl_80541DBC; /* 5.0f */

void fn_801F3668(UnkActor_8032B0A4* self);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
void* fn_801F856C(void); /* actor manager */
s32 fn_8023A240(void);
Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8030C2A8(void* self, const Vec3f* pos); /* is the position on screen? */
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 squaredDistanceXY(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return square(dx) + square(dy);
}

static inline bool UnkActor_isOnPlayerLayer(const UnkActor_8032B0A4* self, s32 player) {
    s32 layer = self->mLayer;

    return layer == fn_8023DE58(player);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8032BB90(UnkActor_8032B0A4* self) {
    for (s32 i = 0; i < 4; i++) {
        if (fn_8023A51C(i) != TRUE || !UnkActor_isOnPlayerLayer(self, i)) {
            continue;
        }

        const Vec3f* playerPos = fn_8023A478(i);
        const Vec3f* pos = &self->getPos();
        f32 dx = playerPos->x - self->mPos.x;
        f32 dy = playerPos->y - self->mPos.y;

        if (square(dx) + square(dy) > lbl_80541DB8) {
            continue;
        }
        if (fn_8030C2A8(lbl_8053AB10->unk_0x24, pos) == TRUE) {
            self->mPos.z = lbl_80541DBC;
            if (self->mState == 7 || self->unk_0x248 != 0) {
                s32 direction;
                s32 type = 'RUPY';

                if (self->unk_0x248 != 0) {
                    type = 'ESRY';
                    self->unk_0x268 |= self->mParams & 0xF8000000;
                    self->unk_0x268 |= 0x10000;
                    if (self->unk_0x094 == 0x20 || self->unk_0x094 == 0x21) {
                        direction = fn_8023A240();
                    } else if (self->unk_0x248 == 1) {
                        direction = self->unk_0x094 - 0x11;
                    } else {
                        direction = self->unk_0x094 - 0x15;
                    }
                } else {
                    self->unk_0x268 |= 0x2000000;
                    if (self->unk_0x094 == 0x1D || self->unk_0x094 == 0x1E) {
                        direction = fn_8023A240();
                    } else if (self->unk_0x094 >= 4 && self->unk_0x094 <= 7) {
                        direction = self->unk_0x094 - 4;
                    } else {
                        direction = self->unk_0x094 - 8;
                    }
                }

                s32 id = fn_801F8544(fn_801F856C(), type, self->mLayer, &self->mPos, self->unk_0x268);
                if (id >= 0) {
                    UnkActor_8032B0A4* item = (UnkActor_8032B0A4*)fn_801F666C(fn_801F856C(), id);

                    switch (direction) {
                        case 0:
                            item->mVelocity = Vec3f(lbl_80541DB0, lbl_80541D88, lbl_80541DBC);
                            break;
                        case 1:
                            item->mVelocity = Vec3f(lbl_80541DA0, lbl_80541D88, lbl_80541DBC);
                            break;
                        case 2:
                            item->mVelocity = Vec3f(lbl_80541D88, -lbl_80541DA0, lbl_80541DBC);
                            break;
                        case 3:
                            item->mVelocity = Vec3f(lbl_80541D88, lbl_80541DA0, lbl_80541DBC);
                            break;
                    }
                }
                fn_801F3668(self);
            } else {
                s32 direction;

                if (self->unk_0x094 == 0x1F) {
                    direction = fn_8023A240();
                } else {
                    direction = self->unk_0x094 - 0xC;
                }
                switch (direction) {
                    case 0:
                        self->mVelocity = Vec3f(lbl_80541DB0, lbl_80541D88, lbl_80541DBC);
                        break;
                    case 1:
                        self->mVelocity = Vec3f(lbl_80541DA0, lbl_80541D88, lbl_80541DBC);
                        break;
                    case 2:
                        self->mVelocity = Vec3f(lbl_80541D88, -lbl_80541DA0, lbl_80541DBC);
                        break;
                    case 3:
                        self->mVelocity = Vec3f(lbl_80541D88, lbl_80541DA0, lbl_80541DBC);
                        break;
                }
                if (lbl_8053AAF8->unk_0x7E == 1) {
                    self->unk_0x24C = 0x3D9;
                } else {
                    self->unk_0x24C = 0x325;
                }
                self->unk_0x0B0 = 0x20000;
                if (self->unk_0x268 >= 4) {
                    self->unk_0x0B0 = 0x2000A;
                }
                self->mState = 0;
            }

            if ((self->unk_0x094 >= 4 && self->unk_0x094 <= 7) || (self->unk_0x094 >= 0xC && self->unk_0x094 <= 0xF) ||
                self->unk_0x094 == 0x1D || self->unk_0x094 == 0x1F) {
                self->unkVirtual_0x30(0xFF, 1);
            }
            break;
        }
    }
}
#pragma cplusplus reset
