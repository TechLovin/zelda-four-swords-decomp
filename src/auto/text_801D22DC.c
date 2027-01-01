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
    /* 0x0C */ s32 duration;
    /* 0x10 */ s32 value;
    /* 0x14 */ s32 minValue;
    /* 0x18 */ s32 maxValue;
    /* 0x1C */ s32 frameIndex;
    /* 0x20 */ u8 skipUpdate;
    /* 0x24 */ FrameCtrl frameCtrl;
} AnimPlayer;

extern const f32 lbl_8053F040;
extern const f32 lbl_8053F044;

void fn_800C3608(FrameCtrl* self, s16 endFrame); /* J3DFrameCtrl::init */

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
    AnimFrame* entry = anim->anims[anim->animIndex];
    s32 time = 0;
    s32 i = 0;

    for (; entry->value >= 0; entry++, i++) {
        s32 end = time + entry->duration;
        if (time <= frame && frame < end) {
            anim->value = clampValue(entry->value, anim->minValue, anim->maxValue);
            anim->frameIndex = i;
            return;
        }
        time = end;
    }
    anim->value = clampValue(anim->anims[anim->animIndex]->value, anim->minValue, anim->maxValue);
    anim->frameIndex = 0;
}

static inline f32 clampF(f32 value, f32 min, f32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

static inline void setFrame(AnimPlayer* anim, f32 frame) {
    frame = clampF(frame, lbl_8053F040, anim->duration);
    if (frame == anim->duration) {
        if (anim->frameCtrl.attribute == 2) {
            frame = lbl_8053F040;
        } else {
            frame -= lbl_8053F044;
        }
    }
    anim->frameCtrl.frame = frame;
    updateValue(anim);
}

void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, u8 keepFrame) {
    AnimFrame* entry;
    f32 frame;

    anim->animIndex = index;
    entry = anim->anims[anim->animIndex];
    for (anim->duration = 0; entry->value >= 0; entry++) {
        anim->duration += entry->duration;
    }
    if (mode != 2) {
        anim->duration--;
    }
    frame = anim->frameCtrl.frame;
    fn_800C3608(&anim->frameCtrl, anim->duration);
    anim->frameCtrl.attribute = mode;
    if (keepFrame) {
        f32 maxFrame = anim->duration;
        if (frame > maxFrame) {
            frame = maxFrame;
        } else if (frame < lbl_8053F040) {
            frame = lbl_8053F040;
        }
        if (frame == anim->duration) {
            if (anim->frameCtrl.attribute == 2) {
                frame = lbl_8053F040;
            } else {
                frame -= lbl_8053F044;
            }
        }
        anim->frameCtrl.frame = frame;
        updateValue(anim);
        anim->skipUpdate = 0;
    } else {
        updateValue(anim);
        anim->skipUpdate = 1;
    }
}
