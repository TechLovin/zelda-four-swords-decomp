// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x238 - 0x9C];
    /* 0x238 */ s32 unk_0x238; /* countdown to the next frame */
    /* 0x23C */ u8 unk_0x23C[0x24C - 0x23C];
    /* 0x24C */ s32 unk_0x24C; /* frame */
    /* 0x250 */ u8 unk_0x250[0x258 - 0x250];
    /* 0x258 */ s32 unk_0x258; /* sprite index */
    /* 0x25C */ u8 unk_0x25C[0x28C - 0x25C];
    /* 0x28C */ s32 unk_0x28C; /* first sprite index of the animation */
    /* 0x290 */ s32 unk_0x290; /* animation */
    /* 0x294 */ u8 unk_0x294[0x298 - 0x294];
    /* 0x298 */ u8 unk_0x298; /* animation finished */
} UnkActor;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801AE5AC(UnkActor* self) {
    if (self->unk_0x238 == 0) {
        switch (self->unk_0x290) {
            case 0:
                self->unk_0x238 = 6;
                self->unk_0x258 = self->unk_0x28C;
                self->unk_0x258 += self->unk_0x98 * 3 + self->unk_0x24C;
                self->unk_0x24C++;
                if (self->unk_0x24C > 2) {
                    self->unk_0x24C = 0;
                    fn_801F0E34(self, 0x50029, 0);
                }
                break;
            case 1:
                self->unk_0x238 = 9;
                self->unk_0x258 = self->unk_0x28C;
                self->unk_0x258 += self->unk_0x98 * 3 + self->unk_0x24C;
                if (self->unk_0x24C == 0) {
                    fn_801F0E34(self, 0x5002A, 0);
                }
                self->unk_0x24C++;
                if (self->unk_0x24C > 2) {
                    self->unk_0x24C = 2;
                    self->unk_0x298 = TRUE;
                }
                break;
            case 2:
                self->unk_0x238 = 9;
                self->unk_0x258 = self->unk_0x28C;
                self->unk_0x258 += self->unk_0x98 * 2 + self->unk_0x24C;
                self->unk_0x24C++;
                if (self->unk_0x24C > 1) {
                    self->unk_0x24C = 1;
                    self->unk_0x298 = TRUE;
                }
                break;
            case 3:
                self->unk_0x258 = self->unk_0x28C;
                self->unk_0x258 += self->unk_0x98;
                break;
            case 4:
                if (self->unk_0x24C > 2) {
                    self->unk_0x24C = 3;
                    self->unk_0x298 = TRUE;
                } else {
                    self->unk_0x258 = self->unk_0x28C;
                    self->unk_0x258 += self->unk_0x24C;
                    self->unk_0x238 = 10;
                    self->unk_0x24C++;
                }
                break;
        }
    }
}
