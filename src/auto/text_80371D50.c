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
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum.add(b);
    return sum;
}

/* same actor as in text_8036FDAC.c */
struct UnkActor_80371D50 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 unk_0x238; // counter
    /* 0x23C */ u8 unk_0x23C[0x294 - 0x23C];
    /* 0x294 */ Vec3f mPartPos[4];
    /* 0x2C4 */ Vec3f mPartHome[4];
    /* 0x2F4 */ Vec3f mPartVelocity[4];
    /* 0x324 */ u8 unk_0x324[0x340 - 0x324];
    /* 0x340 */ s32 unk_0x340[4];
    /* 0x350 */ s32 unk_0x350[4];
    /* 0x360 */ u8 unk_0x360[0x398 - 0x360];
    /* 0x398 */ u8 unk_0x398;
};

extern "C" {
extern const s32 lbl_80474EE0[4]; /* unk_0x350 of the parts in formation 3 */
extern const s32 lbl_80474EF0[4]; /* unk_0x340 of the parts in formation 3 */
extern s8 lbl_8053AD61;           /* lbl_8050C870 is initialised */
extern s8 lbl_8053AD62;           /* lbl_8050C8A0 is initialised */
extern Vec3f lbl_8050C870[4];     /* offsets of the parts in formation 3 */
extern Vec3f lbl_8050C8A0[4];     /* offsets of the parts in formation 0 */
extern const f32 lbl_80542DC4;    /* 0.0f */
extern const f32 lbl_80542DC8;    /* 16.0f */
extern const f32 lbl_80542DCC;    /* 32.0f */
extern const f32 lbl_80542E44;    /* -16.0f */
extern const f32 lbl_80542E48;    /* 10.0f */

void fn_80371D50(UnkActor_80371D50* self, s32 formation);
}

/* Sends a part to a new place, which it reaches in 10 frames. */
static inline void UnkActor_movePart(UnkActor_80371D50* self, s32 i, const Vec3f& offset) {
    self->mPartHome[i] = self->mPos + offset;
    self->mPartVelocity[i] = Vec3f((self->mPartHome[i].x - self->mPartPos[i].x) / lbl_80542E48,
                                   (self->mPartHome[i].y - self->mPartPos[i].y) / lbl_80542E48, lbl_80542DC4);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80371D50(UnkActor_80371D50* self, s32 formation) {
    s32 i;

    self->unk_0x238 = 0x80;
    self->unk_0x398 = 0;
    switch (formation) {
    case 3:
        if (!lbl_8053AD61) {
            lbl_8050C870[0] = Vec3f(lbl_80542DC4, lbl_80542DC4, lbl_80542DC4);
            lbl_8050C870[1] = Vec3f(lbl_80542E44, lbl_80542DC8, lbl_80542DC4);
            lbl_8050C870[2] = Vec3f(lbl_80542DC8, lbl_80542DC8, lbl_80542DC4);
            lbl_8050C870[3] = Vec3f(lbl_80542DC4, lbl_80542DCC, lbl_80542DC4);
            lbl_8053AD61 = 1;
        }
        for (i = 0; i < 4; i++) {
            UnkActor_movePart(self, i, lbl_8050C870[i]);
            self->unk_0x350[i] = lbl_80474EE0[i];
            self->unk_0x340[i] = lbl_80474EF0[i];
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            UnkActor_movePart(self, i, Vec3f(lbl_80542DC8 * i, lbl_80542DC4, lbl_80542DC4));
            self->unk_0x350[i] = 0x388;
            self->unk_0x340[i] = 0;
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            UnkActor_movePart(self, i, Vec3f(lbl_80542DC4, lbl_80542DC8 * i, lbl_80542DC4));
            self->unk_0x350[i] = 0x38E;
            self->unk_0x340[i] = 2;
        }
        break;
    case 0:
        if (!lbl_8053AD62) {
            lbl_8050C8A0[0] = Vec3f(lbl_80542DC4, lbl_80542DC4, lbl_80542DC4);
            lbl_8050C8A0[1] = Vec3f(lbl_80542DC8, lbl_80542DC4, lbl_80542DC4);
            lbl_8050C8A0[2] = Vec3f(lbl_80542DC4, lbl_80542DC8, lbl_80542DC4);
            lbl_8050C8A0[3] = Vec3f(lbl_80542DC8, lbl_80542DC8, lbl_80542DC4);
            lbl_8053AD62 = 1;
        }
        for (i = 0; i < 4; i++) {
            UnkActor_movePart(self, i, lbl_8050C8A0[i]);
            self->unk_0x350[i] = 0x391;
            self->unk_0x340[i] = 3;
        }
        break;
    }
}
#pragma cplusplus reset
