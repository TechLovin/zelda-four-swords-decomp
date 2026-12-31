// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame {
    /* 0x0 */ s16 value;
    /* 0x2 */ s16 duration;
} AnimFrame;

// J3DFrameCtrl
typedef struct FrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 attribute;
    /* 0x05 */ u8 state;
    /* 0x06 */ s16 start;
    /* 0x08 */ s16 end;
    /* 0x0A */ s16 loop;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 frame;
} FrameCtrl;

typedef struct AnimPlayer {
    /* 0x00 */ AnimFrame** anims;
    /* 0x04 */ s32 animCount;
    /* 0x08 */ s32 animIndex;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 value;
    /* 0x14 */ s32 minValue;
    /* 0x18 */ s32 maxValue;
    /* 0x1C */ s32 frameIndex;
    /* 0x20 */ u8 skipUpdate;
    /* 0x24 */ FrameCtrl frameCtrl;
} AnimPlayer;

void fn_800C3BD8(FrameCtrl* ctrl);

static inline s32 clampValue(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

// Finds the entry the current frame falls in and takes its value.
static inline void updateValue(AnimPlayer* anim) {
    f32 frame = anim->frameCtrl.frame;
    AnimFrame* frames = anim->anims[anim->animIndex];
    AnimFrame* entry;
    s32 time = 0;
    s32 i = 0;

    for (entry = frames; entry->value >= 0; entry++, i++) {
        f32 start = time;
        time += entry->duration;
        if (start <= frame && frame < time) {
            anim->value = clampValue(entry->value, anim->minValue, anim->maxValue);
            anim->frameIndex = i;
            return;
        }
    }
    anim->value = clampValue(frames->value, anim->minValue, anim->maxValue);
    anim->frameIndex = 0;
}

void fn_801D1C18(AnimPlayer* anim) {
    AnimFrame* frames;
    f32 frame;
    f32 start;
    s32 time;
    s32 i;

    if (anim->animIndex >= 0 && anim->animIndex < anim->animCount) {
        if (anim->skipUpdate) {
            anim->skipUpdate = FALSE;
            return;
        }

        fn_800C3BD8(&anim->frameCtrl);
        frame = anim->frameCtrl.frame;
        frames = anim->anims[anim->animIndex];
        time = 0;
        for (i = 0; frames[i].value >= 0; i++) {
            start = time;
            time += frames[i].duration;
            if (start <= frame && frame < time) {
                anim->value = clampValue(frames[i].value, anim->minValue, anim->maxValue);
                anim->frameIndex = i;
                return;
            }
        }
        anim->value = clampValue(frames[0].value, anim->minValue, anim->maxValue);
        anim->frameIndex = 0;
    }
}
