// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    void grow(f32 amount) {
        left -= amount;
        top -= amount;
        right += amount;
        bottom += amount;
    }
    bool contains(f32 x, f32 y) const { return x >= left && y >= top && x < right && y < bottom; }
    bool contains(const Vec3f& pos) const {
        return pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0x48];
    /* 0x48 */ u8 unk_0x48[8]; // buttons
    /* 0x50 */ u8 unk_0x50[0xB4 - 0x50];
    /* 0xB4 */ u8 unk_0xB4;
};

struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x344; // velocity when thrown back
    /* 0x0350 */ Vec3f unk_0x350; // velocity
    /* 0x035C */ u8 unk_0x35C[0x368 - 0x35C];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 unk_0x374[0x3B4 - 0x374];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FA - 0x3B8];
    /* 0x03FA */ u8 unk_0x3FA; // frame counter
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC; // step
    /* 0x03FD */ u8 unk_0x3FD; // animation frame
    /* 0x03FE */ u8 unk_0x3FE[0xBF0 - 0x3FE];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0x11E9 - 0xBF4];
    /* 0x11E9 */ u8 unk_0x11E9;
};

extern "C" {
extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8054028C; /* 0.0f */
extern const f32 lbl_80540298; /* 32.0f */
extern const f32 lbl_8054029C; /* 0.5f */
extern const f32 lbl_805402A0; /* 3.0f */
extern const f32 lbl_805402A8; /* 4.0f */
extern const f32 lbl_805402B8; /* 0.25f */
extern const f32 lbl_805402D4; /* -16.0f */
extern const f32 lbl_805402DC; /* -4.0f */
extern const f32 lbl_80540304; /* -2.0f */

u8 fn_80234B24(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
s32 fn_8024189C(UnkPlayer* player); // health
s32 fn_802486A0(UnkPlayer* player); // mode of the player's group
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
void fn_80268B3C(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8054028C) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8054029C * guess * (lbl_805402A0 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_80540298 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

/* same as fn_8025197C */
static inline u8 UnkPlayer_isButtonPressed(UnkPlayer* self, u8 arg1) {
    UnkBF0* temp = self->unk_0xBF0;
    int i;

    for (i = 0; i < 8; i++) {
        if (arg1 == 0 && i >= 4) {
            return FALSE;
        }
        if (temp->unk_0xB4 == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (temp->unk_0x48[i] == 1) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802791B0(UnkPlayer* self) {
    if (self->unk_0x3FC == 0) {
        Vec3f_addTo(&self->mPos, &self->unk_0x350);
        if (self->mPos.z < lbl_8054028C) {
            self->mPos.z = lbl_8054028C;
        }
        self->unk_0x350.z -= lbl_805402B8;
        if (self->unk_0x350.z < lbl_805402DC) {
            self->unk_0x350.z = lbl_805402DC;
        }
        self->unk_0x11E9 = 1;

        int layer = self->mLayer;
        UnkBox box = fn_802D6A9C()->getLayerBox(layer);
        box.grow(lbl_805402D4);

        if (UnkPlayer_isButtonPressed(self, 1) || !box.contains(self->mPos.x, self->mPos.y) ||
            (fn_80240808(self) && fn_802486A0(self) != 4 && !fn_80234B24(fn_80240644(self)))) {
            if (self->unk_0x3FA >= 20) {
                if (fn_8024189C(self) <= 0) {
                    fn_80251AEC(self, 0x33);
                } else {
                    self->unk_0x344.x = self->unk_0x350.x;
                    self->unk_0x344.y = self->unk_0x350.y;
                    self->unk_0x344.z = self->unk_0x350.z;
                    self->unk_0x344.z = lbl_8054028C;
                    Vec3f_normalize(&self->unk_0x344);
                    Vec3f_scale(&self->unk_0x344, lbl_80540304);
                    self->unk_0x344.z = lbl_805402A8;
                    self->unk_0x3FC++;
                }
            }
        }
    } else {
        Vec3f_addTo(&self->mPos, &self->unk_0x344);
        if (self->mPos.z < lbl_8054028C && self->unk_0x344.z < lbl_8054028C) {
            self->mPos.z = lbl_8054028C;
            Vec3f_set(&self->unk_0x368, self->unk_0x344.x, self->unk_0x344.y, lbl_8054028C);
            Vec3f_set(&self->unk_0x344, lbl_8054028C, lbl_8054028C, lbl_8054028C);
            fn_80251AEC(self, 0);
        } else if (self->unk_0x344.z >= lbl_805402DC) {
            self->unk_0x344.z -= lbl_805402B8;
            if (self->unk_0x344.z < lbl_805402DC) {
                self->unk_0x344.z = lbl_805402DC;
            }
        }
    }

    if (self->unk_0x3FA < 20) {
        self->unk_0x3FA++;
    }
    if (self->unk_0x3FA < 10) {
        self->unk_0x3FD = 0;
    } else if (self->unk_0x3FA < 14) {
        self->unk_0x3FD = 1;
    } else {
        self->unk_0x3FD = 2;
    }
    fn_80268B3C(self);
}
#pragma cplusplus reset
