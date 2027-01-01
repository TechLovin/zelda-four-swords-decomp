// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor_8031179C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ f32 mRect[4]; // area where the players are checked
    /* 0x240 */ Vec2f mTarget;
    /* 0x248 */ u8 unk_0x248[0x250 - 0x248];
    /* 0x250 */ s32 mPlayerIndex;
    /* 0x254 */ u8 unk_0x254[0x259 - 0x254];
    /* 0x259 */ u8 unk_0x259;
} UnkActor_8031179C;

extern UnkClass_8053AED0* lbl_8053AED0;

u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
u16 fn_80226998(Vec2f* pos, s32 layer); /* tile at pos */
s32 fn_8022CAF8(s32 player); /* mode of a player */
u8 fn_8022E438(s32 index, s32 otherIndex); /* are two players in the same group */
u8 fn_8023A97C(s32 index, f32* rect, s32 arg2, f32* outCenter);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);

static inline void showMessage(UnkActor_8031179C* self, s32 player, u32 messageIndex) {
    if (player == self->mPlayerIndex || (fn_8022E438(player, self->mPlayerIndex) && fn_8022CAF8(player) == 4)) {
        fn_8043D67C(lbl_8053AED0, messageIndex, player, 0);
    }
}

void fn_8031179C(UnkActor_8031179C* self) {
    Vec2f pos;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023A97C(i, self->mRect, 0, &pos.x) && fn_80226998(&pos, 0) == 0x1B0) {
            if (!self->unk_0x259) {
                showMessage(self, self->mPlayerIndex, 0x826);
            } else {
                s32 dx = (fn_80067334(pos.x) & ~0xF) + 8 - (s32)self->mTarget.x;
                s32 dy = (fn_80067334(pos.y) & ~0xF) + 8 - (s32)self->mTarget.y;

                if (dy < -48) {
                    showMessage(self, i, 0x825);
                } else if (dy > 48) {
                    showMessage(self, i, 0x826);
                } else if (dx < -48) {
                    showMessage(self, i, 0x827);
                } else if (dx > 48) {
                    showMessage(self, i, 0x828);
                } else if (dy < -16) {
                    showMessage(self, i, 0x829);
                } else if (dy > 16) {
                    showMessage(self, i, 0x82A);
                } else if (dx < -16) {
                    showMessage(self, i, 0x82B);
                } else if (dx > 16) {
                    showMessage(self, i, 0x82C);
                } else if (dy < -8) {
                    showMessage(self, i, 0x82D);
                } else if (dy > 8) {
                    showMessage(self, i, 0x82E);
                } else if (dx < -8) {
                    showMessage(self, i, 0x82F);
                } else if (dx > 8) {
                    showMessage(self, i, 0x830);
                } else {
                    fn_802D8050(fn_802D6A9C(), 0x14, TRUE, 0xFF);
                }
            }
        }
    }
}
