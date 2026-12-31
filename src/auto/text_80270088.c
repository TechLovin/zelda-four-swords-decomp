// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x118C];
    /* 0x118C */ s32 unk_0x118C[4];   /* input timers, newest first */
    /* 0x119C */ u8 unk_0x119C[4][4]; /* stick direction history, newest first: right, left, down, up */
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
