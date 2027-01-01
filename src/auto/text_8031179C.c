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
