// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct AnimFrame AnimFrame;
typedef struct UnkEffect UnkEffect;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ f32 speed;
    /* 0x34 */ u8 unk_0x34[0x4];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkList_801DAEAC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mEntries[30];
    /* 0x80 */ s32 mCount;
    /* 0x84 */ s16 unk_0x84;
} UnkList_801DAEAC; // size 0x88

typedef struct UnkActor_801DBCEC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x114 - 0xB4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x16C - 0x118];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x194 - 0x170];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x198 - 0x195];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B4 - 0x2A8];
    /* 0x2B4 */ Vec2f unk_0x2B4;
    /* 0x2BC */ u8 unk_0x2BC[0x2E4 - 0x2BC];
    /* 0x2E4 */ UnkEffect* mEffect;
} UnkActor_801DBCEC;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const AnimFrame* lbl_8053A148[1];
extern const f32 lbl_8053F2E0;
extern const f32 lbl_8053F2E4; // 0.0f
extern const f32 lbl_8053F300;
extern const f32 lbl_8053F328;
extern const f32 lbl_8053F32C;
extern const f32 lbl_8053F330;
extern const f32 lbl_8053F334;
extern const f32 lbl_8053F338;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801DBCEC* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
UnkList_801DAEAC* fn_801DAC6C(void);
void fn_801DAF14(UnkList_801DAEAC* self, s32 value);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_rotate(Vec2f* self, s16 angle) {
    f32 x = self->x;

    self->x = x * cosShort(angle) - self->y * sinShort(angle);
    self->y = x * sinShort(angle) + self->y * cosShort(angle);
}

void fn_801DBCEC(UnkActor_801DBCEC* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053F328;
    self->unk_0x64 = lbl_8053F32C;
    self->unk_0x68 = lbl_8053F330;
    self->unk_0x6C = lbl_8053F330;
    self->unk_0x80 = lbl_8053F2E0;
    self->unk_0x84 = lbl_8053F2E0;
    self->unk_0x88 = lbl_8053F300;
    self->unk_0x8C = lbl_8053F300;
    self->unk_0xB0 = 0x10101;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x20;
    self->unk_0x114 = 2;
    self->unk_0x194 = 1;
    if (self->unk_0x16C == -1) {
        s32 distance;
        s16 angle = fn_801CD664(0x3800);
        if (fn_801CD664(2) == 0) {
            angle = -angle;
        }
        distance = fn_801CD664(60) + 1;
        self->unk_0x2B4.x = lbl_8053F2E4;
        self->unk_0x2B4.y = lbl_8053F334 * distance;
        Vec2f_rotate(&self->unk_0x2B4, -angle);
    }
    self->mState = 0;
    self->unk_0x24C = 0;
    if (self->unk_0x16C == -1) {
        self->unk_0x250 = fn_801CD664(1) + 1;
    } else {
        self->unk_0x250 = fn_801CD664(61) + 30;
    }
    self->unk_0x254 = lbl_8053F2E4;
    self->unk_0x258 = lbl_8053F2E4;
    fn_801D2608(&self->mAnim, lbl_8053A148, 1);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    self->mAnim.speed = lbl_8053F338;
    fn_801D1D60(&self->mAnim);
    self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x258, 1, 0, 0, 0, 1, lbl_8053F2E0);
    if (self->unk_0x16C == -1) {
        fn_801DAF14(fn_801DAC6C(), self->unk_0x198);
    }
}
