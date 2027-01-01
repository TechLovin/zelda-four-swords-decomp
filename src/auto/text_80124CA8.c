// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

/* same object as in text_80124278.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 unk_0x098; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F[0x230 - 0x11F];
    /* 0x230 */ u8 anim[0x330 - 0x230]; /* AnimPlayer */
    /* 0x330 */ u8 unk_0x330;
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 unk_0x333; /* unk_0x354 is counting */
    /* 0x334 */ u8 unk_0x334;
    /* 0x335 */ u8 unk_0x335; /* unk_0x378 is counting */
    /* 0x336 */ u8 unk_0x336[0x354 - 0x336];
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ u8 unk_0x358[0x378 - 0x358];
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ u8 unk_0x37C[0x3C8 - 0x37C];
    /* 0x3C8 */ s32 unk_0x3C8;
    /* 0x3CC */ s32 unk_0x3CC; /* flag index */
} UnkActor;

void fn_80121764(UnkActor* self);
void fn_80121ABC(UnkActor* self);
s32 fn_80121D68(UnkActor* self);
void fn_80121F34(UnkActor* self);
void fn_80121FA8(UnkActor* self);
void fn_8012202C(UnkActor* self);
void fn_801220C4(UnkActor* self);
s32 fn_8012285C(UnkActor* self); /* a player's index */
s32 fn_80123E80(UnkActor* self, s32 state);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F3604(UnkActor* self);
void fn_801F6884(void* self);
void* fn_801F856C(void);       /* actor manager */
s32 fn_80230CFC(s32 index);    /* the player's direction */
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

void fn_80124CA8(UnkActor* self, s32 state) {
    self->unk_0x330 = FALSE;
    self->unk_0x335 = FALSE;
    self->unk_0x378 = 0;

    switch (state) {
        case 0:
            self->unk_0x330 = TRUE;
            fn_801D22DC((AnimPlayer*)self->anim, 7, 2, 0);
            break;
        case 4:
            self->unk_0x11E = TRUE;
            fn_801F3604(self);
            break;
        case 5:
            fn_8012202C(self);
            break;
        case 6:
            fn_80121FA8(self);
            fn_801D22DC((AnimPlayer*)self->anim, 2, 2, 0);
            break;
        case 7:
            fn_801D22DC((AnimPlayer*)self->anim, fn_80230CFC(fn_8012285C(self)), 2, 0);
            self->unk_0x333 = FALSE;
            self->unk_0x354 = 0;
            break;
        case 8:
            fn_801D22DC((AnimPlayer*)self->anim, fn_80230CFC(fn_8012285C(self)), 2, 0);
            break;
        case 9:
            fn_801D22DC((AnimPlayer*)self->anim, self->unk_0x098 + 10, 0, 0);
            self->unk_0x333 = TRUE;
            fn_801F0E34(self, 0x40071, 0);
            self->unk_0x3C8 = 0;
            fn_80121F34(self);
            break;
        case 10:
            fn_801D22DC((AnimPlayer*)self->anim, 4, 0, 0);
            fn_801F0E34(self, 0x40072, 0);
            break;
        case 11:
            fn_801F6884(fn_801F856C());
            fn_80121764(self);
            break;
        case 12:
            fn_801D22DC((AnimPlayer*)self->anim, 2, 2, 0);
            fn_80121764(self);
            fn_80121ABC(self);
            self->unk_0x333 = TRUE;
            break;
        case 14:
            fn_80121D68(self);
            fn_801220C4(self);
            break;
        case 13:
            self->unk_0x331 = FALSE;
            break;
        case 17:
            fn_802D8050(fn_802D6A9C(), self->unk_0x3CC, TRUE, 0xFF);
            self->unk_0x11C = FALSE;
            break;
    }
    fn_80123E80(self, state);
}
