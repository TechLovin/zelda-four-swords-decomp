// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* See text_80217CD8.c */
typedef struct UnkStruct_80217CD8 {
    /* 0x00 */ void* mEmitter1;
    /* 0x04 */ void* mEmitter2;
    /* 0x08 */ u8 unk_0x08[0x10];
    /* 0x18 */ void* mActor;
} UnkStruct_80217CD8; // size 0x1C

/* See text_801E4A18.c */
typedef struct UnkTimer {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkTimer; // size 0x14

#pragma cplusplus on
/* Same object as fn_801D4C70 */
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual bool unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x018;
    /* 0x024 */ u8 unk_0x024[0x3C - 0x24];
    /* 0x03C */ Vec2f mVelocity;
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x448 - 0x24C];
    /* 0x448 */ UnkStruct_80217CD8 unk_0x448;
    /* 0x464 */ u8 unk_0x464[0x52C - 0x464];
    /* 0x52C */ UnkTimer unk_0x52C;
    /* 0x540 */ UnkTimer unk_0x540;
    /* 0x554 */ UnkTimer unk_0x554;
    /* 0x568 */ u8 unk_0x568[0x5B4 - 0x568];
    /* 0x5B4 */ s32 unk_0x5B4;  /* frames since the last change of direction */
    /* 0x5B8 */ s32 mDirection; /* 0 to 3: +x, -x, +y, -y */
    /* 0x5BC */ Vec2f mTarget;
    /* 0x5C4 */ u8 unk_0x5C4[0x5D1 - 0x5C4];
    /* 0x5D1 */ u8 unk_0x5D1;  /* countdown */
    /* 0x5D2 */ s16 unk_0x5D2; /* angle */
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F0C8;     /* 0.0f */
extern const f32 lbl_8053F0EC;     /* 90.0f */
extern const f32 lbl_8053F104;     /* 1.4f */
extern const f32 lbl_8053F108;     /* 500.0f */
extern const f32 lbl_8053F10C;     /* 2.5f */
extern const f32 lbl_8053F110;     /* 31.9f */

u8 fn_801CD2F8(s32 layer);
s32 fn_801CD580(s32 exclude); /* random direction other than exclude */
void fn_801CE32C(UnkActor* self);
f32 fn_801E4A18(UnkTimer* timer);
void fn_80217CD8(UnkStruct_80217CD8* self);
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_copy(Vec2f* dst, const Vec2f* src) {
    dst->x = src->x;
    dst->y = src->y;
}

/* As at the start of fn_801CE5D4 */
static inline void UnkActor_restoreZ(UnkActor* self) {
    self->mPos.z = self->unk_0x018.z;
    self->mVelocityZ = self->unk_0x23C;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801D4ED4(UnkActor* self) {
    bool isMoving = false;

    if (self->unk_0x5D1 != 0) {
        self->unk_0x5D1--;
        if (self->unk_0x5D1 == 0) {
            Vec2f direction;

            fn_80217CD8(&self->unk_0x448);
            Vec2f_set(&direction, getSin(self->unk_0x5D2), getCos(self->unk_0x5D2));
            self->mVelocity.x = lbl_8053F104 * direction.x;
            self->mVelocity.y = lbl_8053F104 * direction.y;
        }
    }

    switch (self->mState) {
        case 6:
            if (self->unk_0x230 & 1) {
                self->mPos.z = self->unk_0x018.z;
                self->mVelocityZ = self->unk_0x23C;
                isMoving = true;
            }
            break;
        case 7:
            self->mPos.z = lbl_8053F108;
            break;
        case 0:
        case 11:
        case 23:
        case 24:
        case 25:
        case 26:
            break;
        default: {
            Vec2f oldTarget;
            Vec3f pos;
            bool isTurning;

            Vec2f_set(&oldTarget, self->mTarget.x, self->mTarget.y);
            switch (self->mDirection) {
                case 0:
                    self->mTarget.x += lbl_8053F10C;
                    break;
                case 1:
                    self->mTarget.x -= lbl_8053F10C;
                    break;
                case 2:
                    self->mTarget.y += lbl_8053F10C;
                    break;
                case 3:
                    self->mTarget.y -= lbl_8053F10C;
                    break;
            }

            Vec3f_set(&pos, self->mTarget.x, self->mTarget.y, lbl_8053F0C8);
            isTurning = false;
            if (self->unkVirtual_0x4C(self->mLayer, &pos)) {
                self->mTarget.x = oldTarget.x;
                self->mTarget.y = oldTarget.y;
                isTurning = true;
            } else {
                self->unk_0x5B4++;
                if (self->unk_0x5B4 >= 60) {
                    isTurning = true;
                }
            }
            if (isTurning) {
                self->mDirection = fn_801CD580(self->mDirection);
                self->unk_0x5B4 = 0;
            }
            if (!(self->unk_0x230 & 7)) {
                isMoving = true;
            }
            break;
        }
    }

    if (isMoving) {
        fn_801CE32C(self);
    }

    switch (self->mState) {
        case 1: {
            f32 z = self->mPos.z;

            if (z < lbl_8053F0EC) {
                self->mPos.z = lbl_8053F0EC;
            }
            break;
        }
        default:
            if (!fn_801CD2F8(self->mLayer)) {
                f32 z = self->mPos.z;

                if (z > lbl_8053F108) {
                    z = lbl_8053F108;
                } else if (z < lbl_8053F110) {
                    z = lbl_8053F110;
                }
                self->mPos.z = z;
            }
            break;
    }

    fn_801E4A18(&self->unk_0x52C);
    fn_801E4A18(&self->unk_0x540);
    fn_801E4A18(&self->unk_0x554);
}
#pragma cplusplus reset
