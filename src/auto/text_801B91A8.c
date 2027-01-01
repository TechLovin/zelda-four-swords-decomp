// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x44];
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x98; /* direction index */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
} UnkActor;

extern const f32 lbl_8053EB20; /* 0.0f */
extern const f32 lbl_8053EB38;
extern const f32 lbl_8053EB50; /* 2.0f */
extern const f32 lbl_8053EB5C;
extern const f32 lbl_8053EB60;
extern const f32 lbl_8053EB64;

s32 fn_801CD354(s32 index);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CF6B8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801B91A8(UnkActor* self, s32 state) {
    switch (state) {
        case 0:
            self->unk_0x250 = fn_801CD664(16) + 30;
            self->unk_0x258 = lbl_8053EB5C;
            if (self->mState != 4) {
                self->unk_0x98 = fn_801CF6B8(self);
            }
            break;
        case 1:
        case 4:
            if (state == 1) {
                if (self->unk_0x230 & 0x2000) {
                    fn_801F0E34(self, 0x50016, 0);
                } else {
                    fn_801F0E34(self, 0x50017, 0);
                }
            } else {
                if (self->unk_0x230 & 0x2000) {
                    fn_801F0E34(self, 0x50021, 0);
                } else {
                    fn_801F0E34(self, 0x50022, 0);
                }
            }
            self->unk_0x250 = -1;
            self->unk_0x98 = fn_801CD354(self->unk_0x98);
            self->unk_0x258 = lbl_8053EB60;
            self->unk_0x254 = lbl_8053EB60;
            if (self->unk_0x230 & 0x2000) {
                self->unk_0x44 = lbl_8053EB50;
            } else {
                self->unk_0x44 = lbl_8053EB38;
            }
            break;
        case 2:
            self->unk_0x250 = fn_801CD664(101) + 400;
            self->unk_0x258 = lbl_8053EB20;
            break;
        case 3:
            self->unk_0x250 = fn_801CD664(11) + 30;
            self->unk_0x258 = lbl_8053EB20;
            break;
        case 5:
            self->unk_0x250 = fn_801CD664(1) + 540;
            self->unk_0x98 = fn_801CD354(self->unk_0x98);
            self->unk_0x258 = lbl_8053EB64;
            self->unk_0x254 = lbl_8053EB64;
            self->unk_0x44 = lbl_8053EB50;
            break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}
