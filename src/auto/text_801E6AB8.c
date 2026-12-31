// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* One key of an animation; a list ends with a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct UnkStruct_801E6AB8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 unk_0x0D;
    /* 0x0E */ u8 unk_0x0E;
    /* 0x0F */ u8 unk_0x0F;
    /* 0x10 */ u8 anim[0x28]; /* AnimPlayer, constructed by fn_801D267C */
} UnkStruct_801E6AB8;

extern const AnimFrame* lbl_8053A158[1];

void* fn_801D267C(void* self);
void fn_801D2608(void* anim, const AnimFrame** anims, s32 count);

UnkStruct_801E6AB8* fn_801E6AB8(UnkStruct_801E6AB8* self) {
    self->unk_0x00 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 1;
    fn_801D267C(self->anim);
    self->unk_0x0C = 0;
    self->unk_0x0D = 0;
    self->unk_0x0E = 0;
    self->unk_0x0F = 0;
    fn_801D2608(self->anim, lbl_8053A158, 1);
    return self;
}
