// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u8 mAlpha;
} UnkPaneMove;

typedef struct UnkStruct_803D3EC8 {
    /* 0x0000 */ u8 unk_0x0000[0x14];
    /* 0x0014 */ UnkPaneMove* unk_0x14;
    /* 0x0018 */ UnkPaneMove* unk_0x18;
    /* 0x001C */ UnkPaneMove* unk_0x1C[2];
    /* 0x0024 */ UnkPaneMove* unk_0x24;
    /* 0x0028 */ u8 unk_0x0028[0x2C - 0x28];
    /* 0x002C */ UnkPaneMove* unk_0x2C[8];
    /* 0x004C */ UnkPaneMove* unk_0x4C;
    /* 0x0050 */ u8 unk_0x0050[0x84 - 0x50];
    /* 0x0084 */ s16 mTimer;
    /* 0x0086 */ u8 unk_0x0086[0x216C - 0x86];
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E[0x2176 - 0x216E];
    /* 0x2176 */ u8 unk_0x2176;
} UnkStruct_803D3EC8;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0xEE];
    /* 0xEE */ s16 unk_0xEE; /* frames before the first panes move */
    /* 0xF0 */ s16 unk_0xF0; /* frames their movement takes */
    /* 0xF2 */ s16 unk_0xF2; /* the same for the pane at 0x18 */
    /* 0xF4 */ s16 unk_0xF4;
    /* 0xF6 */ s16 unk_0xF6; /* the same for the panes at 0x1C */
    /* 0xF8 */ s16 unk_0xF8;
    /* 0xFA */ s16 unk_0xFA; /* frames between the panes at 0x1C */
} UnkStruct_8050DB0C;

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_805434C0;
extern const f32 lbl_805434C4;
extern const f32 lbl_805434C8;
extern const f32 lbl_805434CC;
extern const f32 lbl_805434D0;
extern const f32 lbl_805434D4;

u8 fn_80402628(UnkPaneMove* self, s16 duration, u8 start, u8 end);
u8 fn_8040271C(UnkPaneMove* self, s16 duration, f32 start, f32 end);
/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_803D49A4(UnkStruct_803D3EC8* self);

void fn_803D3EC8(UnkStruct_803D3EC8* self) {
    s16 delay0 = lbl_8050DB0C.unk_0xEE;
    s16 duration0 = lbl_8050DB0C.unk_0xF0;
    s16 delay1 = lbl_8050DB0C.unk_0xF2;
    s16 duration1 = lbl_8050DB0C.unk_0xF4;
    s16 delay2 = lbl_8050DB0C.unk_0xF6;
    s16 duration2 = lbl_8050DB0C.unk_0xF8;
    s16 interval = lbl_8050DB0C.unk_0xFA;
    u8 arrived0 = FALSE;
    u8 arrived1 = FALSE;
    u8 arrived2 = FALSE;
    s32 i;
    s32 j;

    self->mTimer++;

    if (self->mTimer > delay0) {
        arrived0 = fn_80402940(self->unk_0x24, duration0, 0, lbl_805434C0, lbl_805434C4);
        if (self->unk_0x2176) {
            fn_80402940(self->unk_0x4C, duration0, 0, lbl_805434C0, lbl_805434C8);
        }
        fn_80402628(self->unk_0x14, duration0, self->unk_0x14->mAlpha, 0);
        for (i = 0; i < 8; i++) {
            fn_8040271C(self->unk_0x2C[i], duration0, lbl_805434CC, lbl_805434D0);
            fn_80402628(self->unk_0x2C[i], duration0, self->unk_0x2C[i]->mAlpha, 0);
        }
        fn_803D49A4(self);
    }

    if (self->mTimer > delay1) {
        arrived1 = fn_80402940(self->unk_0x18, duration1, 0, lbl_805434C0, lbl_805434C4);
    }

    for (j = 0; j < 2; j++) {
        if (self->mTimer > delay2 + j * interval) {
            arrived2 = fn_80402940(self->unk_0x1C[j], duration2, 0, lbl_805434C0, lbl_805434D4);
        }
    }

    if (arrived0 && arrived1 && arrived2) {
        self->mState = self->mNextState;
    }
}
