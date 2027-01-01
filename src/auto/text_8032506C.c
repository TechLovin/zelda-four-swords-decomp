// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* The actor of text_803264C0.c, text_80326208.c and text_80325754.c. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x234 - 0x48];
    /* 0x234 */ f32 mGravity;
    /* 0x238 */ u8 unk_0x238[0x24C - 0x238];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x260 - 0x250];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x270 - 0x264];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274;
    /* 0x275 */ u8 unk_0x275;
    /* 0x276 */ u8 unk_0x276;
    /* 0x277 */ u8 unk_0x277;
} UnkActor;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern const f32 lbl_80541BC8; /* 0.0f */
extern const f64 lbl_80541BD8; /* -0.7 */
extern const f32 lbl_80541BE0; /* -0.0f */
extern const f32 lbl_80541BE4; /* 1.25f */
extern const f32 lbl_80541BE8; /* 2.5f */
extern const f32 lbl_80541BEC; /* -1.25f */
extern const f32 lbl_80541BF0; /* -2.5f */

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void UnkActor_move(UnkActor* self, f32 x, f32 y, f32 z) {
    Vec3f offset;

    offset.x = x;
    offset.y = y;
    offset.z = z;
    Vec3f_add(&self->mPos, &offset);
}

/* turns round after hitting a wall */
static inline void UnkActor_bounce(UnkActor* self) {
    if (self->mGravity > lbl_80541BC8) {
        if (self->mVelocity.x > lbl_80541BC8) {
            self->mVelocity.x = -self->mVelocity.x;
        } else {
            self->mGravity = -self->mGravity;
        }
    } else {
        if (self->mVelocity.x > lbl_80541BC8) {
            self->mGravity = -self->mGravity;
        } else {
            self->mVelocity.x = -self->mVelocity.x;
        }
    }
}

void fn_8032506C(UnkActor* self) {
    Vec3f normal;
    s32 layer = self->mLayer;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0) {
        Vec3f_add(&self->mPos, &self->mVelocity);
        if (fn_801F2618(self, &normal, 0) == TRUE) {
            if (lbl_80541BC8 != normal.x) {
                if (self->unk_0x275) {
                    self->mVelocity.x = self->mVelocity.x * lbl_80541BD8;
                    self->mVelocity.y = -self->mVelocity.x;
                    self->unk_0x275 = 0;
                } else {
                    self->mVelocity.x = -self->mVelocity.x;
                }
            } else {
                if (self->unk_0x275) {
                    self->mVelocity.y = self->mVelocity.y * lbl_80541BD8;
                    self->mVelocity.x = self->mVelocity.y;
                    self->unk_0x275 = 0;
                } else {
                    self->mVelocity.y = -self->mVelocity.y;
                }
            }
        }
    } else if (self->unk_0x276 == 1) {
        if (self->unk_0x260 == 1) {
            UnkActor_move(self, self->mVelocity.x, lbl_80541BC8, lbl_80541BC8);
            if (fn_801F2618(self, NULL, 0)) {
                UnkActor_bounce(self);
                self->mVelocity.y = lbl_80541BC8;
                self->unk_0x276 = 0;
            }
            if (self->unk_0x276 == 1) {
                self->mVelocity.y += self->mGravity;
                UnkActor_move(self, lbl_80541BC8, self->mVelocity.y, lbl_80541BC8);
                if (fn_801F2618(self, NULL, 0)) {
                    self->mVelocity.y = lbl_80541BC8;
                    self->unk_0x277 = 0;
                } else if (self->unk_0x24C <= 0 && self->unk_0x277 == 0) {
                    if (self->mVelocity.x < lbl_80541BC8) {
                        if (self->mGravity > lbl_80541BC8) {
                            self->mVelocity.x = -self->mVelocity.x;
                        }
                        self->mVelocity.y = lbl_80541BE0;
                        if (self->unk_0x270 == 1) {
                            self->mGravity = lbl_80541BE4;
                        } else {
                            self->mGravity = lbl_80541BE8;
                        }
                    } else {
                        if (self->mGravity < lbl_80541BC8) {
                            self->mVelocity.x = -self->mVelocity.x;
                        }
                        self->mVelocity.y = lbl_80541BC8;
                        if (self->unk_0x270 == 1) {
                            self->mGravity = lbl_80541BEC;
                        } else {
                            self->mGravity = lbl_80541BF0;
                        }
                    }
                    self->unk_0x276 = 0;
                }
            }
        }
    } else if (self->unk_0x260 == 1) {
        UnkActor_move(self, lbl_80541BC8, self->mVelocity.x, lbl_80541BC8);
        if (fn_801F2618(self, NULL, 0)) {
            UnkActor_bounce(self);
            self->mVelocity.y = lbl_80541BC8;
            self->unk_0x276 = 1;
        }
        if (self->unk_0x276 == 0) {
            self->mVelocity.y += self->mGravity;
            UnkActor_move(self, self->mVelocity.y, lbl_80541BC8, lbl_80541BC8);
            if (fn_801F2618(self, NULL, 0)) {
                self->mVelocity.y = lbl_80541BC8;
            } else {
                if (self->mVelocity.x < lbl_80541BC8) {
                    if (self->mGravity > lbl_80541BC8) {
                        self->mVelocity.x = -self->mVelocity.x;
                    }
                    self->mVelocity.y = lbl_80541BC8;
                    if (self->unk_0x270 == 1) {
                        self->mGravity = lbl_80541BE4;
                    } else {
                        self->mGravity = lbl_80541BE8;
                    }
                } else {
                    if (self->mGravity < lbl_80541BC8) {
                        self->mVelocity.x = -self->mVelocity.x;
                    }
                    self->mVelocity.y = lbl_80541BC8;
                    if (self->unk_0x270 == 1) {
                        self->mGravity = lbl_80541BEC;
                    } else {
                        self->mGravity = lbl_80541BF0;
                    }
                }
                self->unk_0x276 = 1;
            }
        }
    }
}
