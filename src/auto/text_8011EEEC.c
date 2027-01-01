// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct JPABaseEmitter;

/* same actor as in text_8011F314.c */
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
};

extern "C" {
extern const f32 lbl_8053C8F8; /* 32.0f */
extern const f32 lbl_8053C8FC;
extern const f32 lbl_8053C900;
extern const f32 lbl_8053C910;
extern const f32 lbl_8053C914;

u8 fn_8013CAA4(JPABaseEmitter* self, f32 angle);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f& pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8011EEEC(Actor* self);
}

static inline const Vec3f& getMiddlePos(Actor* self, s32 i) {
    return Vec3f(self->mPos.x, self->mPos.y + lbl_8053C8FC * (i - 1), lbl_8053C900);
}

static inline const Vec3f& getFirstEndPos(Actor* self) {
    switch (self->unk_0x234) {
        case 1:
            return Vec3f(self->mPos.x, lbl_8053C8F8 + self->mPos.y, self->mPos.z);
        default:
            return Vec3f(self->mPos.x - lbl_8053C8F8, self->mPos.y, self->mPos.z);
    }
}

static inline const Vec3f& getSecondEndPos(Actor* self) {
    switch (self->unk_0x234) {
        case 1:
            return Vec3f(self->mPos.x, self->mPos.y - lbl_8053C8F8, self->mPos.z);
        default:
            return Vec3f(lbl_8053C8F8 + self->mPos.x, self->mPos.y, self->mPos.z);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8011EEEC(Actor* self) {
    JPABaseEmitter* first;
    JPABaseEmitter* second;

    switch (self->unk_0x234) {
        case 1:
            switch (self->unk_0x234) {
                case 1:
                    first = fn_8013CC50(self->mLayer, Vec3f(self->mPos.x, lbl_8053C8F8 + self->mPos.y, self->mPos.z),
                        0xCA, 0, 0, NULL, NULL, 1, lbl_8053C910);
                    break;
                default:
                    first = fn_8013CC50(self->mLayer, Vec3f(self->mPos.x - lbl_8053C8F8, self->mPos.y, self->mPos.z),
                        0xCA, 0, 0, NULL, NULL, 1, lbl_8053C910);
                    break;
            }
            second = fn_8013CC50(self->mLayer, getSecondEndPos(self), 0xCA, 0, 0, NULL, NULL, 1, lbl_8053C910);

            if (first != NULL) {
                fn_8013CAA4(first, lbl_8053C914);
            }
            if (second != NULL) {
                fn_8013CAA4(second, lbl_8053C914);
            }
            break;
        default:
            if (self->unk_0x241) {
                for (s32 i = 0; i < 3; i++) {
                    fn_8013CC50(self->mLayer,
                        Vec3f(self->mPos.x, self->mPos.y + lbl_8053C8FC * (i - 1), lbl_8053C900),
                        0x125, 0, 0, NULL, NULL, 1, lbl_8053C910);
                }
                fn_8013CC50(self->mLayer,
                    self->unk_0x234 == 1 ? Vec3f(self->mPos.x, lbl_8053C8F8 + self->mPos.y, self->mPos.z)
                                         : Vec3f(self->mPos.x - lbl_8053C8F8, self->mPos.y, self->mPos.z),
                    0x126, 0, 0, NULL, NULL, 1, lbl_8053C910);
                fn_8013CC50(self->mLayer, getSecondEndPos(self), 0x126, 0, 0, NULL, NULL, 1, lbl_8053C910);
            } else {
                fn_8013CC50(self->mLayer,
                    self->unk_0x234 == 1 ? Vec3f(self->mPos.x, lbl_8053C8F8 + self->mPos.y, self->mPos.z)
                                         : Vec3f(self->mPos.x - lbl_8053C8F8, self->mPos.y, self->mPos.z),
                    0xCA, 0, 0, NULL, NULL, 1, lbl_8053C910);
                fn_8013CC50(self->mLayer, getSecondEndPos(self), 0xCA, 0, 0, NULL, NULL, 1, lbl_8053C910);
            }
            break;
    }
}
#pragma cplusplus reset
