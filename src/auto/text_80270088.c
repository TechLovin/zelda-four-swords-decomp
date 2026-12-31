// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x118C];
    /* 0x118C */ s32 unk_0x118C[4];   /* input timers, newest first */
    /* 0x119C */ u8 unk_0x119C[4][4]; /* stick direction history, newest first: x > 0, x < 0, y < 0, y > 0 */
} UnkPlayer;

extern const f32 lbl_8054028C; /* 0.0f */

f32 fn_80246F28(UnkPlayer* player); /* stick magnitude */
f32 fn_8024712C(UnkPlayer* player); /* stick y */
f32 fn_80247330(UnkPlayer* player); /* stick x */

static inline void clearTimers(UnkPlayer* self) {
    self->unk_0x118C[0] = self->unk_0x118C[1] = self->unk_0x118C[2] = self->unk_0x118C[3] = 0;
}

static inline void pushDirection(UnkPlayer* self, int direction) {
    self->unk_0x119C[3][direction] = self->unk_0x119C[2][direction];
    self->unk_0x119C[2][direction] = self->unk_0x119C[1][direction];
    self->unk_0x119C[1][direction] = self->unk_0x119C[0][direction];
    self->unk_0x119C[0][direction] = 1;
}

void fn_80270088(UnkPlayer* self) {
    if (fn_80246F28(self) > lbl_8054028C) {
        if (self->unk_0x119C[0][0] == 0 && self->unk_0x119C[0][1] == 0 && self->unk_0x119C[0][2] == 0 &&
            self->unk_0x119C[0][3] == 0) {
            clearTimers(self);
        }
    } else if (self->unk_0x119C[0][0] == 1 || self->unk_0x119C[0][1] == 1 || self->unk_0x119C[0][2] == 1 ||
               self->unk_0x119C[0][3] == 1) {
        clearTimers(self);
    }

    self->unk_0x118C[3] = self->unk_0x118C[2];
    self->unk_0x118C[2] = self->unk_0x118C[1];
    self->unk_0x118C[1] = self->unk_0x118C[0];
    self->unk_0x118C[0] = 60;

    if (fn_80247330(self) > lbl_8054028C) {
        pushDirection(self, 0);
    }
    if (fn_80247330(self) < lbl_8054028C) {
        pushDirection(self, 1);
    }
    if (fn_8024712C(self) < lbl_8054028C) {
        pushDirection(self, 2);
    }
    if (fn_8024712C(self) > lbl_8054028C) {
        pushDirection(self, 3);
    }
}
