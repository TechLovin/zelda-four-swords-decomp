// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Box2f; // size 0x10

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

/* same object as in text_8026441C.c */
typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mIndex;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x30C - 0x14];
    /* 0x30C */ Vec3f unk_0x30C;
    /* 0x318 */ u8 unk_0x318[0x34C - 0x318];
    /* 0x34C */ f32 unk_0x34C;
    /* 0x350 */ u8 unk_0x350[0x3F0 - 0x350];
    /* 0x3F0 */ s32 unk_0x3F0;
    /* 0x3F4 */ u8 unk_0x3F4[0x3FA - 0x3F4];
    /* 0x3FA */ u8 unk_0x3FA; // animation timer
    /* 0x3FB */ u8 unk_0x3FB; // animation frame
    /* 0x3FC */ u8 unk_0x3FC;
    /* 0x3FD */ u8 unk_0x3FD; // animation phase
    /* 0x3FE */ u8 unk_0x3FE[0x490 - 0x3FE];
    /* 0x490 */ u8 unk_0x490;
    /* 0x491 */ u8 unk_0x491[0x4A0 - 0x491];
    /* 0x4A0 */ Box2f unk_0x4A0;
    /* 0x4B0 */ Box2f unk_0x4B0;
    /* 0x4C0 */ u8 unk_0x4C0[0xBBA - 0x4C0];
    /* 0xBBA */ u8 unk_0xBBA; // moves at double speed
    /* 0xBBC */ f32 unk_0xBBC; // speed
    /* 0xBC0 */ s32 unk_0xBC0;
} UnkPlayer;

extern UnkClass_8053AED0* lbl_8053AED0;
extern const f32 lbl_80540288; /* 1.0f */
extern const f32 lbl_8054028C; /* 0.0f */
extern const f32 lbl_805402A0;
extern const f32 lbl_805402A8; /* 4.0f */
extern const f32 lbl_805402B0;
extern const f32 lbl_805402C8;
extern const f32 lbl_805402CC;
extern const f32 lbl_805402D0;

u8 fn_8022AF5C(void);
u32 fn_80246D1C(UnkPlayer* self, u32 mask);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void UnkPlayer_slowDown(UnkPlayer* self, f32 amount, f32 min) {
    self->unk_0xBBC -= amount;
    if (self->unk_0xBBC < min) {
        self->unk_0xBBC = min;
    }
}

static inline void Box2f_setAround(Box2f* self, const Vec3f* center, f32 size) {
    f32 y = center->y;
    f32 x = center->x;

    self->left = x - size;
    self->top = y - size;
    self->right = size + x;
    self->bottom = size + y;
}

static inline void Box2f_setCenter(Box2f* self, f32 x, f32 y, f32 size) {
    self->left = x - size;
    self->top = y - size;
    self->right = size + x;
    self->bottom = size + y;
}

void fn_8027439C(UnkPlayer* self) {
    if (self->unk_0x3FD == 0) {
        self->unk_0x3FA++;
        if (self->unk_0x3FA <= 7) {
            self->unk_0x3FB = 0;
        } else if (self->unk_0x3FA <= 14) {
            self->unk_0x3FB = 1;
        } else if (self->unk_0x3FA <= 21) {
            self->unk_0x3FB = 2;
        } else if (self->unk_0x3FA <= 28) {
            self->unk_0x3FB = 3;
        } else if (self->unk_0x3FA <= 35) {
            self->unk_0x3FB = 0;
        } else if (self->unk_0x3FA <= 42) {
            self->unk_0x3FB = 1;
        } else if (self->unk_0x3FA <= 49) {
            self->unk_0x3FB = 2;
        } else if (self->unk_0x3FA <= 56) {
            self->unk_0x3FB = 3;
        } else {
            self->unk_0x3FD = 1;
            self->unk_0x3FA = 0;
            self->unk_0x3FB = 0;
            if (self->unk_0x490 == 1) {
                fn_8043D67C(lbl_8053AED0, 0x190, self->mIndex, 0);
                self->unk_0x490 = 0;
            }
        }
    } else if (self->unk_0x3FD == 2) {
        self->unk_0x3FA++;
        if (self->unk_0x3FA <= 7) {
            self->unk_0x3FB = 0;
        } else if (self->unk_0x3FA <= 14) {
            self->unk_0x3FB = 1;
        } else if (self->unk_0x3FA <= 21) {
            self->unk_0x3FB = 2;
        } else if (self->unk_0x3FA <= 28) {
            self->unk_0x3FB = 3;
        } else if (self->unk_0x3FA <= 35) {
            self->unk_0x3FB = 0;
        } else if (self->unk_0x3FA <= 42) {
            self->unk_0x3FB = 1;
        } else {
            self->unk_0x3FD = 1;
            self->unk_0x3FA = 0;
            self->unk_0x3FB = 0;
        }
    } else {
        if (self->unk_0xBC0 > 0 || (fn_80246D1C(self, 0x200) != 0 && !fn_8022AF5C())) {
            self->unk_0xBBA = 1;
        }
        if (self->unk_0xBBA == 1) {
            self->unk_0x3FA += 2;
        } else {
            self->unk_0x3FA++;
        }
        if (self->unk_0x3FA >= 19) {
            self->unk_0x3FB = 0;
            self->unk_0x3FA = 0;
            if (self->unk_0xBBA == 1) {
                self->unk_0xBBC = lbl_805402A8;
            } else {
                self->unk_0xBBC = lbl_805402A0;
            }
            self->unk_0xBBA = 0;
        }
        if (self->unk_0x3FA < 7) {
            self->unk_0x3FB = 0;
        } else if (self->unk_0x3FA < 12) {
            self->unk_0x3FB = 1;
        } else {
            self->unk_0x3FB = 2;
        }
        if (self->unk_0x3FB >= 1) {
            self->unk_0xBBC -= lbl_805402C8;
            if (self->unk_0xBBC < lbl_805402B0) {
                self->unk_0xBBC = lbl_805402B0;
            }
        }
        if (self->mPos.z > lbl_8054028C) {
            if (self->unk_0x34C > lbl_80540288) {
                self->unk_0x3FB = 2;
            } else {
                self->unk_0x3FB = 0;
            }
        }
    }

    Box2f_setCenter(&self->unk_0x4B0, self->mPos.x, self->mPos.y, lbl_805402CC);
    Box2f_setCenter(&self->unk_0x4A0, self->mPos.x, self->mPos.y, lbl_805402D0);
    Vec3f_set(&self->unk_0x30C, lbl_8054028C, lbl_8054028C, lbl_8054028C);
    Vec3f_addTo(&self->unk_0x30C, &self->mPos);
    self->unk_0x3F0 = -1;
}
