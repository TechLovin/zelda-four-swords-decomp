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

typedef struct UnkPane_803D4770 {
    /* 0x00 */ u8 unk_0x00[0xB0];
    /* 0xB0 */ u8 unk_0xB0;
} UnkPane_803D4770;

typedef struct UnkPaneHolder_803D4770 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkPane_803D4770* unk_0x04;
} UnkPaneHolder_803D4770;

typedef struct UnkStruct_803D4770 {
    /* 0x0000 */ u8 unk_0x0000[0x14];
    /* 0x0014 */ UnkPaneMove* unk_0x14;
    /* 0x0018 */ UnkPaneMove* unk_0x18;
    /* 0x001C */ UnkPaneMove* unk_0x1C[2];
    /* 0x0024 */ UnkPaneMove* unk_0x24;
    /* 0x0028 */ UnkPaneHolder_803D4770* unk_0x28;
    /* 0x002C */ UnkPaneMove* unk_0x2C[8];
    /* 0x004C */ UnkPaneMove* unk_0x4C;
    /* 0x0050 */ u8 unk_0x0050[0x80 - 0x50];
    /* 0x0080 */ s16 unk_0x80;
    /* 0x0082 */ u8 unk_0x0082[0x84 - 0x82];
    /* 0x0084 */ s16 mTimer;
    /* 0x0086 */ u8 unk_0x0086[0x216C - 0x86];
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 unk_0x2170[0x2176 - 0x2170];
    /* 0x2176 */ u8 unk_0x2176;
} UnkStruct_803D4770;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0xC8];
    /* 0xC8 */ s16 unk_0xC8; /* frames before the pane at 0x14 fades in */
    /* 0xCA */ s16 unk_0xCA; /* frames the fade takes */
    /* 0xCC */ s16 unk_0xCC; /* the same for the panes at 0x24 and 0x4C */
    /* 0xCE */ s16 unk_0xCE;
    /* 0xD0 */ s16 unk_0xD0; /* the same for the pane at 0x18, first movement */
    /* 0xD2 */ s16 unk_0xD2;
    /* 0xD4 */ s16 unk_0xD4; /* the same for the panes at 0x1C */
    /* 0xD6 */ s16 unk_0xD6;
    /* 0xD8 */ s16 unk_0xD8; /* frames between the panes at 0x1C */
    /* 0xDA */ u8 unk_0xDA[0xDE - 0xDA];
    /* 0xDE */ s16 unk_0xDE; /* the same for the panes at 0x2C */
    /* 0xE0 */ s16 unk_0xE0;
    /* 0xE2 */ s16 unk_0xE2; /* frames the second movement of the pane at 0x18 takes */
} UnkStruct_8050DB0C;

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_805434C0;
extern const f32 lbl_805434C8;
extern const f32 lbl_805434CC;
extern const f32 lbl_805434D0;
extern const f32 lbl_805434D4;
extern const f32 lbl_805434E8;
extern const f32 lbl_805434EC;
extern const f32 lbl_805434F0;

u8 fn_80402628(UnkPaneMove* self, s16 duration, u8 start, u8 end);
u8 fn_8040271C(UnkPaneMove* self, s16 duration, f32 start, f32 end);
/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_803D49A4(UnkStruct_803D4770* self);

static inline u8 fadeIn(UnkPaneMove* pane, s16 duration) {
    return fn_80402628(pane, duration, 0, pane->mAlpha);
}

static inline void showPane(UnkPaneHolder_803D4770* holder) {
    holder->unk_0x04->unk_0xB0 = TRUE;
}

static inline u8 openPanes(UnkStruct_803D4770* self, s16 duration) {
    u8 arrived;
    s32 i;

    for (i = 0; i < 8; i++) {
        arrived = fn_8040271C(self->unk_0x2C[i], duration, lbl_805434D0, lbl_805434CC);
        fn_80402628(self->unk_0x2C[i], duration, 0, self->unk_0x2C[i]->mAlpha);
    }
    fn_803D49A4(self);
    return arrived;
}

static inline void finishMove(UnkStruct_803D4770* self) {
    self->unk_0x216F = 3;
    self->unk_0x80 = 30;
    showPane(self->unk_0x28);
    self->mState = self->mNextState;
}

void fn_803D4770(UnkStruct_803D4770* self) {
    s16 delay0 = lbl_8050DB0C.unk_0xC8;
    s16 duration0 = lbl_8050DB0C.unk_0xCA;
    s16 delay1 = lbl_8050DB0C.unk_0xCC;
    s16 duration1 = lbl_8050DB0C.unk_0xCE;
    s16 delay2 = lbl_8050DB0C.unk_0xD0;
    s16 duration2 = lbl_8050DB0C.unk_0xD2;
    s16 returnDuration2 = lbl_8050DB0C.unk_0xE2;
    s16 delay3 = lbl_8050DB0C.unk_0xD4;
    s16 duration3 = lbl_8050DB0C.unk_0xD6;
    s16 interval = lbl_8050DB0C.unk_0xD8;
    s16 delay4 = lbl_8050DB0C.unk_0xDE;
    s16 duration4 = lbl_8050DB0C.unk_0xE0;
    u8 arrived0 = FALSE;
    u8 arrived1 = FALSE;
    u8 arrived2 = FALSE;
    u8 arrived3 = FALSE;
    u8 arrived4 = FALSE;
    s32 i;
    s32 j;

    self->mTimer++;

    if (self->mTimer > delay0) {
        arrived0 = fn_80402628(self->unk_0x14, duration0, 0, self->unk_0x14->mAlpha);
    }

    if (self->mTimer > delay1) {
        arrived1 = fn_80402940(self->unk_0x24, duration1, 0, lbl_805434E8, lbl_805434C0);
        if (self->unk_0x2176) {
            fn_80402940(self->unk_0x4C, duration1, 0, lbl_805434C8, lbl_805434C0);
        }
    }

    if (self->mTimer > delay2 + duration2) {
        arrived2 = fn_80402940(self->unk_0x18, returnDuration2, 0, lbl_805434EC, lbl_805434C0);
    } else if (self->mTimer > delay2) {
        fn_80402940(self->unk_0x18, duration2, 0, lbl_805434F0, lbl_805434EC);
    }

    for (i = 0; i < 2; i++) {
        if (self->mTimer > delay3 + i * interval) {
            arrived3 = fn_80402940(self->unk_0x1C[i], duration3, 0, lbl_805434D4, lbl_805434C0);
        }
    }

    if (self->mTimer > delay4) {
        for (j = 0; j < 8; j++) {
            arrived4 = fn_8040271C(self->unk_0x2C[j], duration4, lbl_805434D0, lbl_805434CC);
            fn_80402628(self->unk_0x2C[j], duration4, 0, self->unk_0x2C[j]->mAlpha);
        }
        fn_803D49A4(self);
    }

    if (arrived0 && arrived1 && arrived2 && arrived3 && arrived4) {
        self->unk_0x216F = 3;
        self->unk_0x80 = 30;
        self->unk_0x28->unk_0x04->unk_0xB0 = TRUE;
        self->mState = self->mNextState;
    }
}
