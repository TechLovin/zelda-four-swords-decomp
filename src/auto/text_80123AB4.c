// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x9C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ AnimPlayer mAnim;
    /* 0x268 */ u8 unk_0x268[0x374 - 0x268];
    /* 0x374 */ s32 unk_0x374; /* frames until the direction changes */
} UnkActor;

extern const f32 lbl_8053C9B4;

void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);

// Same code as fn_80122730, inlined here.
static inline void setDirection(UnkActor* self, s32 direction, u8 useAltAnim, u8 delayed) {
    if (direction < 0) {
        return;
    }

    if (delayed) {
        self->unk_0x374++;
        if (self->unk_0x374 >= 10) {
            self->unk_0x374 = 10;
        }
        if (self->unk_0x374 < 10) {
            return;
        }
        self->unk_0x374 = 0;
    }

    self->unk_0x98 = direction;
    if (useAltAnim) {
        direction += 5;
    }
    if (direction != self->mAnim.unk_0x8) {
        fn_801D22DC(&self->mAnim, direction, 2, 0);
        fn_801D1F14(&self->mAnim, lbl_8053C9B4);
    }
}

void fn_80123AB4(UnkActor* self, s32 arg1, s32 arg2, f32 maxDistance) {
    s32 direction;
    s32 player;
    f32 distance;
    u16 angle;

    fn_801EEC98(self, self->unk_0x198, &angle, &direction, &distance, &player, arg1, arg2);
    if (direction >= 0 && !(distance > maxDistance)) {
        setDirection(self, direction, TRUE, TRUE);
    }
}
