// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x18[0x230];
    /* 0x248 */ s32 mState;
} UnkActor;

/* Singleton (lbl_804CCDB8): up to 0x20 ids, then their count */
typedef struct UnkActorList {
    /* 0x00 */ s32 mIds[0x20];
    /* 0x80 */ s32 mCount;
} UnkActorList;

u8 fn_801CD2F8(s32 arg0);
UnkActorList* fn_80212AC0(void);
void fn_80212AF0(UnkActorList* self, Vec3f* position);

static inline u8 isState11Or12(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 11:
        case 12:
            result = TRUE;
            break;
    }
    return result;
}

void fn_801DE740(UnkActor* self) {
    if (isState11Or12(self) && !fn_801CD2F8(self->unk_0x4)) {
        fn_80212AF0(fn_80212AC0(), &self->mPosition);
    }
}
