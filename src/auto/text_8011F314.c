// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct JPABaseEmitter {
    void setGlobalTranslation(const Vec3f& pos) { mGlobalTranslation.set(pos); }

    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ Vec3f mGlobalTranslation;
};

/* same actor as in text_8011F5C0.c */
struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* 1: the emitters are laid out horizontally */
    /* 0x238 */ s32 mFlag;
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242[0x244 - 0x242];
    /* 0x244 */ JPABaseEmitter* mEmitters[3];
    /* 0x250 */ JPABaseEmitter* unk_0x250;
    /* 0x254 */ JPABaseEmitter* unk_0x254;
};

extern "C" {
extern const f32 lbl_8053C8F8; /* 32.0f */
extern const f32 lbl_8053C8FC;
extern const f32 lbl_8053C900;
extern const f32 lbl_8053C910;
extern const f32 lbl_8053C914;
extern const f32 lbl_8053C918;
extern const f32 lbl_8053C91C;

u8 fn_8013CAA4(JPABaseEmitter* self, f32 angle);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8011F314(Actor* self);
}

void fn_8011F314(Actor* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        self->mEmitters[i] = fn_8013CC50(self->mLayer, &self->mPos, 0xC8, 0, 0, NULL, NULL, 1, lbl_8053C910);
    }
    self->unk_0x250 = fn_8013CC50(self->mLayer, &self->mPos, 0xC9, 0, 0, NULL, NULL, 1, lbl_8053C910);
    self->unk_0x254 = fn_8013CC50(self->mLayer, &self->mPos, 0xC9, 0, 0, NULL, NULL, 1, lbl_8053C910);

    Vec3f pos(self->mPos);
    Vec3f pos2(pos);

    switch (self->unk_0x234) {
        case 1:
            for (i = 0; i < 3; i++) {
                pos.x = self->mPos.x + lbl_8053C8FC * (i - 1);
                self->mEmitters[i]->setGlobalTranslation(pos);
                fn_8013CAA4(self->mEmitters[i], lbl_8053C914);
            }
            pos2.y -= lbl_8053C8F8;
            self->unk_0x250->setGlobalTranslation(pos2);
            fn_8013CAA4(self->unk_0x250, lbl_8053C914);
            pos2.y += lbl_8053C918;
            self->unk_0x254->setGlobalTranslation(pos2);
            fn_8013CAA4(self->unk_0x254, lbl_8053C914);
            break;
        case 0:
        default:
            pos.y = self->mPos.y + lbl_8053C91C;
            self->mEmitters[0]->setGlobalTranslation(pos);
            pos.y = self->mPos.y + lbl_8053C900;
            self->mEmitters[1]->setGlobalTranslation(pos);
            pos.y = self->mPos.y + lbl_8053C8FC;
            self->mEmitters[2]->setGlobalTranslation(pos);
            pos2.x -= lbl_8053C8F8;
            self->unk_0x250->setGlobalTranslation(pos2);
            pos2.x += lbl_8053C918;
            self->unk_0x254->setGlobalTranslation(pos2);
            break;
    }
}
