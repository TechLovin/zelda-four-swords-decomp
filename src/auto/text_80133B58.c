// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_80133B58 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 pad_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 pad_0x240[0x38];
    /* 0x278 */ void* unk_0x278[2];
} UnkActor_80133B58;

extern const f32 lbl_8053CD34;

void fn_801EE434(void* arg0);
void fn_801F3668(UnkActor_80133B58* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7A08(void* manager, u32 type); /* first actor id with that name, -1 if none */
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline void UnkActor_setState(UnkActor_80133B58* self, s32 state) {
    s32 i;

    self->mState = state;
    switch (self->mState) {
    case 0:
        self->unk_0x238 = -1;
        break;
    case 2:
        self->unk_0x23C = lbl_8053CD34;
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            fn_801EE434(self->unk_0x278[i]);
            self->unk_0x278[i] = NULL;
        }
        fn_801F3668(self);
        break;
    }
}

/* Moves the actor to state 2 unless it is in state 1. */
static inline u8 UnkActor_start(UnkActor_80133B58* self) {
    if (self->mState == 1) {
        return FALSE;
    }
    UnkActor_setState(self, 2);
    return TRUE;
}

/* Starts every actor with that name; returns whether all of them could be. */
static inline BOOL UnkActor_startAll(u32 name) {
    BOOL result = TRUE;
    s32 id = fn_801F7A08(fn_801F856C(), name);

    while (id != -1) {
        UnkActor_80133B58* actor = fn_801F666C(fn_801F856C(), id);
        if (actor == NULL) {
            break;
        }
        if (!UnkActor_start(actor)) {
            result = FALSE;
        }
        id = fn_801F78F4(fn_801F856C(), name, id);
    }
    return result;
}

u8 fn_80133B58(void) {
    u8 result = TRUE;
    s32 id = fn_801F7A08(fn_801F856C(), 'CRNV');

    while (id != -1) {
        UnkActor_80133B58* actor = fn_801F666C(fn_801F856C(), id);
        if (actor == NULL) {
            break;
        }
        if (!UnkActor_start(actor)) {
            result = FALSE;
        }
        id = fn_801F78F4(fn_801F856C(), 'CRNV', id);
    }
    return result;
}
