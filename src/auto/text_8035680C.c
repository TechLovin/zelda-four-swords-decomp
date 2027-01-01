// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkScene;

typedef struct UnkActor_8035680C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mMoveType;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 mTimer; // frames until the next look at the player
    /* 0x248 */ s32 mDirection;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 mType;
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x268 - 0x260];
    /* 0x268 */ u8 unk_0x268;
} UnkActor_8035680C;

extern const f32 lbl_80534C00[]; /* atan table */
extern const f32 lbl_805427E8;   /* 100.0f */
extern const f32 lbl_805427EC;   /* 32768 / pi */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor_8035680C* self, Vec3f* direction, f32* distance, s32 player);
UnkScene* fn_802D6A9C(void);

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return (s32)(radians * lbl_805427EC);
}

void fn_8035680C(UnkActor_8035680C* self) {
    switch (self->mType) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            self->mDirection = 0;
            return;
        case 1:
        case 3:
            if (self->unk_0x268 == 1 && fn_802D6A9C()->unk_0x4 == 1 && fn_802D6A9C()->unk_0x8 == 1) {
                self->mDirection = 0;
                return;
            }
            break;
    }

    switch (self->mMoveType) {
        case 0:
        case 1:
        case 4:
            if (self->mTimer != 0) {
                self->mTimer--;
            } else {
                Vec3f direction;
                f32 distance;

                self->mTimer = 20;
                fn_801EE558(self, &direction, &distance, 0);
                if (distance < lbl_805427E8) {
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
        case 5:
            if (self->mType == 5) {
                if (self->unk_0x25C > 0) {
                    self->mDirection = 0;
                } else {
                    self->mDirection = 1;
                }
            } else {
                if (self->unk_0x258 > 0) {
                    self->mDirection = 0;
                } else {
                    self->mDirection = 1;
                }
            }
            if (self->mMoveType == 5) {
                self->mDirection ^= 1;
            }
            break;
    }
}
