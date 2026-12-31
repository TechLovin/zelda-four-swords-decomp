// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_802EB27C {
    /* 0x000 */ u8 pad_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C[4];
} UnkClass_802EB27C;

s32 fn_801597B8(void* actor);
void fn_801597C0(void* actor);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);

static inline void* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

BOOL fn_802EB27C(UnkClass_802EB27C* self) {
    void* actor;
    BOOL result = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 id = self->unk_0x24C[i];

        if (id >= 0) {
            void* obj = fn_801F666C(fn_801F856C(), id);

            actor = obj;
            if (actor != NULL && fn_801597B8(actor) == 3) {
                fn_801597C0(actor);
                result = TRUE;
            }
        }
    }
    return result;
}
