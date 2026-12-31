// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkActor;

// List of actors' unk_0x198 values, filled by fn_80131EC0.
typedef struct UnkObject_804BE514 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 mEntries[2];
} UnkObject_804BE514; // size 0xC

extern UnkObject_804BE514* fn_80131F0C(void);
extern UnkActor* fn_80131E30(UnkObject_804BE514* self, s32 index);

BOOL fn_8011FFD0(UnkActor* self) {
    UnkActor* actor;

    if (fn_80131F0C()->mCount < 2) {
        return FALSE;
    }
    actor = fn_80131E30(fn_80131F0C(), 1);
    if (actor == NULL) {
        return FALSE;
    }
    return self->unk_0x198 == actor->unk_0x198;
}
