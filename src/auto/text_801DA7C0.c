/* Functions from 0x801DA7C0 to 0x801DAA48, found by decomp-toolkit. */
#include "common.h"

#define ANIM_FRAME_MAX 0x2F
#define ANIM_PATTERN_END 0xFF

#define ANIM_FLAG_STOPPED 0x1
#define ANIM_FLAG_LOOPED 0x2

typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0;

extern void* lbl_804A4DA8[];
extern const u8* lbl_804A4E68[]; // frames of each pattern, ends with 0xFF
extern const u8* lbl_804A4EA8[]; // duration of each step

static inline void UnkAnim_updateFrame(UnkAnim_801DA7C0* self) {
    self->frame = lbl_804A4E68[self->pattern][self->step];
}

static inline void UnkAnim_start(UnkAnim_801DA7C0* self, s32 pattern, s32 mode) {
    self->pattern = pattern;
    self->timer = 0;
    self->step = 0;
    self->mode = mode;
    self->flags = 0;
    UnkAnim_updateFrame(self);
}

static inline s32 UnkAnim_getFrame(UnkAnim_801DA7C0* self) {
    s32 frame = self->frame;

    if (frame > ANIM_FRAME_MAX) {
        return ANIM_FRAME_MAX;
    }
    if (frame < 0) {
        return 0;
    }
    return frame;
}

void fn_801DA7C0(UnkAnim_801DA7C0* self) {
    if (!(self->flags & ANIM_FLAG_STOPPED)) {
        self->timer++;
        if (self->timer >= lbl_804A4EA8[self->pattern][self->step]) {
            self->timer = 0;
            self->step++;
            if (lbl_804A4E68[self->pattern][self->step] == ANIM_PATTERN_END) {
                if (self->mode == 0) {
                    self->flags |= ANIM_FLAG_STOPPED;
                    self->step--;
                } else {
                    self->flags |= ANIM_FLAG_LOOPED;
                    self->step = 0;
                }
            }
        }
    }
    UnkAnim_updateFrame(self);
}

BOOL fn_801DA894(UnkAnim_801DA7C0* self) {
    BOOL result = FALSE;

    if (self->mode == 2 && !(self->flags & ANIM_FLAG_STOPPED)) {
        if (self->timer + 1 == lbl_804A4EA8[self->pattern][self->step] &&
            lbl_804A4E68[self->pattern][self->step + 1] == ANIM_PATTERN_END) {
            result = TRUE;
        }
    }
    return result;
}

BOOL fn_801DA904(UnkAnim_801DA7C0* self) {
    BOOL result = FALSE;

    if (UnkAnim_getFrame(self) >= 0x1C) {
        result = TRUE;
    }
    return result;
}

void* fn_801DA938(UnkAnim_801DA7C0* self) {
    return lbl_804A4DA8[UnkAnim_getFrame(self)];
}

s32 fn_801DA96C(UnkAnim_801DA7C0* self) {
    s32 frame = self->frame;
    s32 result = frame;

    if (frame > ANIM_FRAME_MAX) {
        result = ANIM_FRAME_MAX;
    } else if (frame < 0) {
        result = 0;
    }
    return result;
}

BOOL fn_801DA994(UnkAnim_801DA7C0* self, s32 pattern, s32 mode) {
    BOOL changed = FALSE;

    if (self->pattern != pattern) {
        UnkAnim_start(self, pattern, mode);
        changed = TRUE;
    }
    return changed;
}

void fn_801DA9E8(UnkAnim_801DA7C0* self, s32 pattern, s32 mode) {
    UnkAnim_start(self, pattern, mode);
}

void fn_801DAA24(UnkAnim_801DA7C0* self) {
    self->pattern = 0;
    self->frame = 0;
    self->timer = 0;
    self->step = 0;
    self->mode = 2;
    self->flags = 0;
}

