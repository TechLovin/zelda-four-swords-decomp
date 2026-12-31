// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8019E37C {
    /* 0x000 */ u8 unk_0x000[0x264];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 mState;
    /* 0x26C */ u8 unk_0x26C[0x28C - 0x26C];
    /* 0x28C */ u8 unk_0x28C;
} UnkObject_8019E37C;

typedef struct UnkShootingScreen {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u8 unk_0x28[4]; /* indexed by fn_8022F340(player) */
    /* 0x2C */ u8 unk_0x2C;    /* bit per entry of unk_0x28 */
} UnkShootingScreen;

extern const f32 lbl_8053E460;
extern const char lbl_80468480[]; /* "enemy_both2_sob.bin" */
extern s32 lbl_804C6330[];        /* indexed by fn_8022F340(player) */
extern UnkShootingScreen* lbl_8053AF10;

void fn_8019E480(UnkObject_8019E37C* self);
void fn_8019E7A4(UnkObject_8019E37C* self);
void fn_801F02BC(UnkObject_8019E37C* self, const char* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6,
                 s32 arg7, s32 arg8);
s32 fn_8022F340(s32 index);
u8 fn_8022F478(s32 index);

static inline void setBit(u8* flags, s32 bit) {
    *flags |= (u8)(1 << bit);
}

void fn_8019E37C(UnkObject_8019E37C* self) {
    s32 i;

    switch (self->mState) {
    case 0:
        fn_801F02BC(self, lbl_80468480, self->unk_0x264 + 0x1AB, lbl_8053E460, lbl_8053E460, 0, 0, 0, 0);
        if (self->unk_0x28C != 0) {
            for (i = 0; i < 4; i++) {
                if (!fn_8022F478(i)) {
                    s32 index = fn_8022F340(i);

                    setBit(&lbl_8053AF10->unk_0x2C, index);
                    lbl_8053AF10->unk_0x28[index] = 10 - lbl_804C6330[index];
                }
            }
        }
        break;
    case 1:
    case 2:
    case 4:
        fn_8019E480(self);
        break;
    case 3:
        fn_8019E7A4(self);
        break;
    }
}
