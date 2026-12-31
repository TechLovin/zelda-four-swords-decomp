/* Functions from 0x80256410 to 0x802565BC, found by decomp-toolkit. */
#include "common.h"

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x24 - 0x14];
    /* 0x024 */ f32 mHomePosX;
    /* 0x028 */ f32 mHomePosY;
    /* 0x02C */ u8 unk_0x02C[0x90 - 0x2C];
    /* 0x090 */ u32 mParams; /* bits 0-6: movement type, bits 17-21: distance in tiles */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection; /* 0: +x, 1: -x, 2: +y, 3: -y */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ u32 mMoveTimer;
    /* 0x234 */ u32 mWaitTimer;
    /* 0x238 */ s16 mRotation;
    /* 0x23A */ s16 mOrbitAngle;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_805400AC; /* move speed */
extern const f32 lbl_805400B4; /* orbit radius */

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s32 UnkActor_getMoveType(const UnkActor* self) {
    return self->mParams & 0x7F;
}

static inline u32 UnkActor_getMoveTime(const UnkActor* self) {
    return ((self->mParams >> 17) & 0x1F) * 32;
}

void fn_80256410(UnkActor* self) {
    if (self->mWaitTimer != 0) {
        self->mWaitTimer--;
        return;
    }

    if (UnkActor_getMoveType(self) == 6 || UnkActor_getMoveType(self) == 7) {
        if (self->mMoveTimer < UnkActor_getMoveTime(self)) {
            self->mMoveTimer++;
        } else {
            self->mWaitTimer = 60;
            self->mMoveTimer = 0;
            switch (self->mDirection) {
            case 0:
                self->mDirection = 1;
                break;
            case 1:
                self->mDirection = 0;
                break;
            case 2:
                self->mDirection = 3;
                break;
            case 3:
                self->mDirection = 2;
                break;
            }
        }
    }

    if (UnkActor_getMoveType(self) < 6) {
        self->mRotation += 0x40;
    }

    if (UnkActor_getMoveType(self) == 6) {
        if (self->mDirection == 0) {
            self->mPosX += lbl_805400AC;
        } else {
            self->mPosX -= lbl_805400AC;
        }
    }

    if (UnkActor_getMoveType(self) == 7) {
        if (self->mDirection == 2) {
            self->mPosY += lbl_805400AC;
        } else {
            self->mPosY -= lbl_805400AC;
        }
    }

    if (UnkActor_getMoveType(self) == 8) {
        self->mOrbitAngle += 0x40;
        self->mPosX = self->mHomePosX + lbl_805400B4 * JMASCos(self->mOrbitAngle);
        self->mPosY = self->mHomePosY + lbl_805400B4 * JMASSin(self->mOrbitAngle);
    }
}
