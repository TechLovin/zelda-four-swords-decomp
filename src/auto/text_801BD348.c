// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same object as in text_801BD198.c */
typedef struct UnkActor_801BD348 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ Rect unk_0x80;
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x2A8 - 0xB4];
    /* 0x2A8 */ s32 mPartCount;
    /* 0x2AC */ s32 mPartIds[16]; /* actor ids */
    /* 0x2EC */ u8 unk_0x2EC;     /* the parts are spawned with parameter 1 if it's 0 */
    /* 0x2F0 */ s32 mSwitch;      /* reverses the rotation while set */
    /* 0x2F4 */ s32 mFirstPart;   /* distance of the first part, in tiles */
    /* 0x2F8 */ s16 mAngleSpeed;
    /* 0x2FA */ s16 mAngle;
    /* 0x2FC */ s16 mPartAngle;
} UnkActor_801BD348;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053EC70;     /* 16.0f */
extern const f32 lbl_8053EC80;     /* 1.0f */
extern const f32 lbl_8053EC84;     /* -1.0f */

void fn_801BD8C0(void* self, const Vec3f* pos, s16 angle);
void fn_801D0E58(UnkActor_801BD348* self);
void fn_801D0ED0(UnkActor_801BD348* self);
void* fn_801F666C(void* manager, s32 id);
u16 fn_801F6874(s32 direction); /* direction to angle */
void* fn_801F856C(void);        /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline s32 clamp(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

/* speed, reversed while the switch is on */
static inline s16 applySwitch(s16 speed, s32 bit) {
    if (bit != 0 && fn_802D800C(fn_802D6A9C(), bit)) {
        speed = -speed;
    }
    return speed;
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* spawns the parts in a row that starts at the actor, along its angle */
static inline void UnkActor_spawnParts(UnkActor_801BD348* self) {
    Vec3f pos;
    f32 stepY;
    f32 stepX;
    s32 params;
    s32 i;

    Vec3f_copy(&pos, &self->mPos);
    stepX = getSin(self->mAngle) * lbl_8053EC70;
    stepY = getCos(self->mAngle) * lbl_8053EC70;
    pos.x += self->mFirstPart * stepX;
    pos.y += self->mFirstPart * stepY;

    for (i = 0; i < self->mPartCount; i++) {
        params = self->unk_0x2EC == 0;
        self->mPartIds[i] = fn_801F9484(fn_801F856C(), 'FBOB', self->mLayer, &pos, params, -1, -1);
        fn_801BD8C0(fn_801F666C(fn_801F856C(), self->mPartIds[i]), &pos, self->mPartAngle);
        pos.x += stepX;
        pos.y += stepY;
    }
}

#pragma cplusplus on
extern "C" void fn_801BD348(UnkActor_801BD348* self) {
    Vec3f pos;
    u32 isClockwise;
    s32 speed;
    s32 direction;
    s32 params;
    s32 i;

    fn_801D0ED0(self);
    if (!((self->mParams >> 17) & 1)) {
        fn_801D0E58(self);
    }

    self->unk_0x2EC = (self->mParams >> 31) ^ 1;
    self->mSwitch = (self->mParams >> 26) & 0x1F;
    speed = clamp((self->mParams >> 24) & 3, 0, 2);
    self->mFirstPart = ((self->mParams >> 20) & 0xF) + 1;
    isClockwise = (self->mParams >> 16) & 1;
    direction = clamp((self->mParams >> 8) & 0xFF, 0, 3);
    self->mPartCount = clamp(self->mParams & 0xFF, 1, 16);
    self->mAngle = fn_801F6874(direction);

    switch (speed) {
        case 0:
            self->mAngleSpeed = 0x80;
            break;
        case 1:
            self->mAngleSpeed = 0x100;
            break;
        default:
            self->mAngleSpeed = 0x40;
            break;
    }
    if (isClockwise == 0) {
        self->mAngleSpeed = -self->mAngleSpeed;
    }

    Rect_set(&self->unk_0x60, lbl_8053EC80, lbl_8053EC80, lbl_8053EC84, lbl_8053EC84);
    Rect_copy(&self->unk_0x70, &self->unk_0x60);
    Rect_set(&self->unk_0x80, lbl_8053EC80, lbl_8053EC80, lbl_8053EC84, lbl_8053EC84);
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;

    if (applySwitch(self->mAngleSpeed, self->mSwitch) < 0) {
        self->mPartAngle = self->mAngle - 0x4000;
    } else {
        self->mPartAngle = self->mAngle + 0x4000;
    }

    const SinCosEntry& entry = lbl_8052EBC0[(u16)self->mAngle >> 5];
    Vec3f_copy(&pos, &self->mPos);
    const f32 stepX = entry.sin * lbl_8053EC70;
    const f32 stepY = entry.cos * lbl_8053EC70;
    pos.x += self->mFirstPart * stepX;
    pos.y += self->mFirstPart * stepY;

    for (i = 0; i < self->mPartCount; i++) {
        params = self->unk_0x2EC == 0;
        self->mPartIds[i] = fn_801F9484(fn_801F856C(), 'FBOB', self->mLayer, &pos, params, -1, -1);
        fn_801BD8C0(fn_801F666C(fn_801F856C(), self->mPartIds[i]), &pos, self->mPartAngle);
        pos.x += stepX;
        pos.y += stepY;
    }
}
#pragma cplusplus reset
