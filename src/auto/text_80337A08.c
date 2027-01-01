// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80337A08 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mMoveType;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mTimer; // frames until the next look at the player
    /* 0x248 */ s32 mDirection;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 mType;
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
} UnkActor_80337A08;

extern const f32 lbl_80534C00[]; /* atan table */
extern const f32 lbl_80542060;
extern const f32 lbl_80542064; /* 32768 / pi */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor_80337A08* self, Vec3f* direction, f32* distance, s32 player);

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return (s32)(radians * lbl_80542064);
}

void fn_80337A08(UnkActor_80337A08* self) {
    s32 x;
    s32 y;
    s32 type = self->mType;
    s32 oldDirection = self->mDirection;

    switch (type) {
        case 5:
        case 6:
        case 14:
            self->mDirection = 0;
            return;
    }

    switch (self->mMoveType) {
        case 0:
        case 1:
        case 4:
            if (self->mTimer != 0) {
                self->mTimer--;
                return;
            } else {
                Vec3f direction;
                f32 distance;

                self->mTimer = 20;
                fn_801EE558(self, &direction, &distance, 0);
                if (distance < lbl_80542060) {
                    u16 angle = atan2Angle(-direction.x, -direction.y);

                    if (angle < 0x2000 || angle >= 0xE000) {
                        self->mDirection = 3;
                    } else if (angle >= 0x2000 && angle < 0x6000) {
                        self->mDirection = 1;
                    } else if (angle >= 0x6000 && angle <= 0xA000) {
                        self->mDirection = 2;
                    } else {
                        self->mDirection = 0;
                    }
                } else {
                    self->mDirection = 3;
                }
            }
            break;
        case 3:
        case 5: {
            s32 xSquared;
            s32 ySquared;

            x = self->unk_0x258;
            y = self->unk_0x25C;
            xSquared = x * x;
            ySquared = y * y;

            switch (type) {
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 15:
                    if (x > 0) {
                        self->mDirection = 0;
                    } else {
                        self->mDirection = 1;
                    }
                    break;
                case 14:
                default:
                    if (xSquared == 0 && ySquared == 0) {
                        self->mDirection = 2;
                    } else if (xSquared > ySquared) {
                        if (x > 0) {
                            self->mDirection = 0;
                        } else {
                            self->mDirection = 1;
                        }
                    } else {
                        if (y > 0) {
                            self->mDirection = 2;
                        } else {
                            self->mDirection = 3;
                        }
                    }
                    break;
            }
            if (self->mMoveType == 5) {
                self->mDirection ^= 1;
            }
            break;
        }
    }

    if (self->mType == 4 &&
        ((self->mDirection >= 2 && oldDirection < 2) || (self->mDirection < 2 && oldDirection >= 2))) {
        self->unk_0x238 = 0;
        self->unk_0x234 = 20;
    }
}
