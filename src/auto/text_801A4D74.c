// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        f32 otherZ = other.z;
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;

        z = otherZ;
        *(__vec2x32float__*)&x = xy;
        return *this;
    }
}; // size 0xC

struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];

    u8 getUnk131DF(s32 layer) const { return unk_0x131DF[layer]; }
};

// Same actor as in text_801A3C50.c
class UnkActor {
public:
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();
    virtual void unkVirtual_0x24();
    virtual void unkVirtual_0x28();
    virtual void unkVirtual_0x2C();
    virtual void unkVirtual_0x30();
    virtual void unkVirtual_0x34();
    virtual void unkVirtual_0x38();
    virtual void unkVirtual_0x3C();
    virtual void unkVirtual_0x40();
    virtual void unkVirtual_0x44();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ Vec3f unk_0x048;
    /* 0x054 */ u8 unk_0x054[0xA0 - 0x54];
    /* 0x0A0 */ s32 unk_0x0A0;
    /* 0x0A4 */ s32 unk_0x0A4;
    /* 0x0A8 */ s32 unk_0x0A8;
    /* 0x0AC */ u8 unk_0x0AC[0xB0 - 0xAC];
    /* 0x0B0 */ u32 unk_0x0B0; // bits 8-11: how the actor reacts to a hit
    /* 0x0B4 */ u8 unk_0x0B4[0xBC - 0xB4];
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0xD8 - 0xC0];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ s32 unk_0x0DC;
    /* 0x0E0 */ u8 unk_0x0E0[0x108 - 0xE0];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ s32 unk_0x10C; // player that hit the actor last
};

extern "C" {
extern s32 lbl_8053A100;
extern const f32 lbl_8053E5C8; /* 1.4f */
extern const f32 lbl_8053E5CC; /* 0.4f */
extern const f32 lbl_8053E5D4; /* 0.0f */
extern const f32 lbl_8053E5DC; /* 32.0f */

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void fn_801F4694(UnkActor* self);
s32 fn_8023AA18(const f32* rect, s32 layer, f32* outCenter);
s32 fn_8023B520(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
s32 fn_801A4D74(UnkActor* self, const f32* rect, f32* outCenter);
}

// fn_801A3C50, inlined
static inline void defeat(UnkActor* self, s32 player) {
    self->mHealth = 0;
    self->unk_0x10C = player;
    Vec3f scale(lbl_8053E5C8, lbl_8053E5CC, lbl_8053E5CC);
    self->unk_0x0A0 = player;
    self->unk_0x048 = scale;
    self->unk_0x0D8 = 0;
    self->unk_0x0DC = 0;
    self->unk_0x0A4 = 0;
    fn_801F4694(self);
    if (self->mLayer >= 8) {
        self->unk_0x0A8 = 30;
    } else {
        self->unk_0x0A8 = 35;
    }
    lbl_8053A100 = player;
    self->unkVirtual_0x44();
}

s32 fn_801A4D74(UnkActor* self, const f32* rect, f32* outCenter) {
    s32 reaction = (self->unk_0x0B0 >> 8) & 0xF;
    s32 player;

    if (reaction == 0) {
        return 0;
    }
    if (!fn_802D6A9C()->getUnk131DF(self->mLayer) && self->mPos.z > lbl_8053E5DC) {
        return 0;
    }
    player = fn_8023AA18(rect, self->mLayer, outCenter);
    if (player < 0) {
        return 0;
    }
    if (reaction != 3) {
        if (self->unk_0x0D8 == 0) {
            s32 health = self->mHealth;

            health -= fn_8023B520(player);
            self->unk_0x10C = player;
            if (health <= 0) {
                health = 0;
                if (self->unk_0x0BC != 3) {
                    defeat(self, player);
                    return 0x28;
                }
            }
            self->mHealth = health;
            fn_801F37AC(self, 0, fn_8023E724(player), 0, 4, -1);
            if (self->unk_0x0BC == 3) {
                self->mVelocity = Vec3f(lbl_8053E5D4, lbl_8053E5D4, lbl_8053E5D4);
            }
            if (player >= 0) {
                lbl_8053A100 = player;
            }
            self->unkVirtual_0x44();
        }
    } else {
        return 0xFF;
    }
    fn_801F0E34(self, 0x4001E, 0);
    return 0x1E;
}
