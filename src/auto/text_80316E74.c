// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct AnimFrame {
    /* 0x0 */ u16 mId;
    /* 0x2 */ s16 mDuration; /* -1: last frame, -2: back to the first frame */
} AnimFrame; /* size = 0x4 */

typedef struct UnkStruct_80316E34 {
    /* 0x00 */ s32 mFrameId;
    /* 0x04 */ s32 mState;
    /* 0x08 */ u8 mFrame;
    /* 0x09 */ u8 mTimer;
    /* 0x0A */ u8 unk_0xA[0xC - 0xA];
    /* 0x0C */ s32 mLayer;
    /* 0x10 */ Vec3f mPos;
} UnkStruct_80316E34;

extern const AnimFrame* lbl_804AADB8[4];
extern const s32 lbl_804715A8[4]; /* sound ids */
extern const f32 lbl_805418B8;

s32 fn_8037E9F4(s32 index);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

s32 fn_80316E74(UnkStruct_80316E34* self, s32 index) {
    s32 soundId = -1;
    s32 state = fn_8037E9F4(index);

    if (state != self->mState) {
        self->mState = state;
        self->mFrame = 0;
        self->mTimer = 0;
        if (state >= 0) {
            soundId = lbl_804715A8[state];
        }
        if (state == 3 && self->mLayer < 8) {
            fn_8013CC50(self->mLayer, &self->mPos, 0x275, 0, 0, NULL, NULL, 1, lbl_805418B8);
            fn_8013CC50(self->mLayer, &self->mPos, 0x276, 0, 0, NULL, NULL, 1, lbl_805418B8);
        }
    }

    if (self->mState >= 0) {
        const AnimFrame* frames = lbl_804AADB8[self->mState];
        s16 duration;

        self->mFrameId = frames[self->mFrame].mId;
        duration = frames[self->mFrame].mDuration;
        if (duration != -1) {
            self->mTimer++;
            if (self->mTimer >= duration) {
                self->mFrame++;
                duration = frames[self->mFrame].mDuration;
                if (duration == -2) {
                    self->mFrame = 0;
                } else if (duration == -1 && self->mLayer < 8) {
                    if (state == 0) {
                        fn_8013CC50(self->mLayer, &self->mPos, 0x275, 0, 0, NULL, NULL, 1, lbl_805418B8);
                    } else if (state == 1) {
                        fn_8013CC50(self->mLayer, &self->mPos, 0x276, 0, 0, NULL, NULL, 1, lbl_805418B8);
                    }
                }
                self->mTimer = 0;
            }
        }
    }
    return soundId;
}
