// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct JPABaseEmitter;

/* same actor as in text_8035CAF8.c */
class UnkClass_8035E394 {
public:
    typedef Vec3f (UnkClass_8035E394::*PathFunc)();

    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x254 - 0x234];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mRadiusX;
    /* 0x25C */ f32 mRadiusY;
    /* 0x260 */ s16 mAngle;
    /* 0x264 */ f32 mCenterX;
    /* 0x268 */ f32 mCenterY;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s16 unk_0x270; // bits 0-1: path function, set by fn_8035CE78
    /* 0x272 */ s8 unk_0x272;
    /* 0x274 */ JPABaseEmitter* mEmitter1;
    /* 0x278 */ JPABaseEmitter* mEmitter2;
};

extern "C" {
extern UnkClass_8035E394::PathFunc lbl_804AD594[3];
extern const s32 lbl_80472730[6];
extern const s16 lbl_80472798[6];
extern const f32 lbl_80542924;
extern const f32 lbl_80542930;
extern const f32 lbl_80542948;
extern const f32 lbl_8054294C;
extern const f32 lbl_80542950;
extern const f32 lbl_80542954;
extern const f32 lbl_80542958;
extern const f32 lbl_8054295C;
extern const f32 lbl_80542960;
extern const f32 lbl_80542964;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
u8 fn_8035C15C(UnkClass_8035E394* self, s32 sequence);
void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2);
f32 fn_80093280(const Vec3f* vec); // length
}

/* a - b in the xy plane */
static inline void Vec3f_subXY(Vec3f* out, const Vec3f* a, const Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = lbl_80542930;
}

/* moves the actor by mSpeed towards target, in the xy plane */
static inline void moveTowards(UnkClass_8035E394* self, const Vec3f& target) {
    Vec3f dest(target);
    Vec3f delta;
    f32 length;

    Vec3f_subXY(&delta, &dest, &self->mPos);
    length = fn_80093280(&delta);
    self->mPos.x += delta.x * self->mSpeed / length;
    self->mPos.y += delta.y * self->mSpeed / length;
}

extern "C" void fn_8035CF50(UnkClass_8035E394* self) {
    Vec3f target;
    f32 length;
    s16 prevAngle;

    if (self->mPos.y < lbl_80542948) {
        f32 height = self->mPos.y - self->mPos.z;

        if (height < lbl_8054294C) {
            self->unk_0x272 = -2;
        } else if (height < lbl_80542924) {
            self->unk_0x272 = -1;
        } else {
            self->unk_0x272 = 0;
        }
    } else {
        self->unk_0x272 = 0;
    }

    if (self->mEmitter1 != NULL) {
        fn_8013CB44(self->mEmitter1, &self->mPos, -1, -1, 1);
    }
    if (self->mEmitter2 != NULL) {
        fn_8013CB44(self->mEmitter2, &self->mPos, -1, -1, 1);
    }
    if (fn_8035C15C(self, 10) == TRUE) {
        fn_8035C1C4(self, 10, lbl_80472730[self->mParams & 7]);
    }

    if ((self->unk_0x270 & 0xC000U) == 0xC000) {
        if (self->mCenterY < lbl_80542950) {
            self->mCenterY += lbl_80542954;
        }
    } else {
        if (self->mSpeed < lbl_80542958) {
            self->mSpeed += lbl_8054295C;
        }
        if (self->mCenterY > lbl_80542960) {
            self->mCenterY -= lbl_80542964;
        }
    }

    prevAngle = self->mAngle;
    Vec3f next = (self->*lbl_804AD594[self->unk_0x270 & 3])();
    target = next;
    Vec3f dest(target);
    Vec3f delta;
    Vec3f_subXY(&delta, &dest, &self->mPos);
    length = fn_80093280(&delta);
    self->mPos.x += delta.x * self->mSpeed / length;
    self->mPos.y += delta.y * self->mSpeed / length;

    if ((self->unk_0x270 & 0xC000U) == 0xC000) {
        if ((u16)self->mAngle >= (u16)lbl_80472798[self->mParams & 7] &&
            (u16)prevAngle < (u16)lbl_80472798[self->mParams & 7]) {
            self->mState = 4;
            self->mAngle = lbl_80472798[self->mParams & 7];
            self->unk_0x272 = 0;
        }
    }
}

#pragma exceptions reset
#pragma cplusplus reset
