/* Functions from 0x801D2608 to 0x801D267C, found by decomp-toolkit. */
#include "common.h"

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ const AnimFrame** anims;
    /* 0x04 */ s32 count;
    /* 0x08 */ u8 unk_0x08[0xC];
    /* 0x14 */ s32 minFrame; /* lowest frame used by any of the animations */
    /* 0x18 */ s32 maxFrame; /* highest one */
} AnimPlayer;

void fn_801D2608(AnimPlayer* self, const AnimFrame** anims, s32 count) {
    s32 i;
    const AnimFrame* frame;

    self->anims = anims;
    self->count = count;
    for (i = 0; i < self->count; i++) {
        for (frame = self->anims[i]; frame->frame >= 0; frame++) {
            self->minFrame = self->minFrame >= frame->frame ? frame->frame : self->minFrame;
            self->maxFrame = self->maxFrame >= frame->frame ? self->maxFrame : frame->frame;
        }
    }
}
