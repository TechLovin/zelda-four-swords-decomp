// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_802EB27C {
    /* 0x000 */ u8 pad_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C[4];
} UnkClass_802EB27C;

typedef struct UnkActor_802EB27C {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_802EB27C;

s32 fn_801597B8(void* actor);
void fn_801597C0(UnkActor_802EB27C* actor);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);

BOOL fn_802EB27C(UnkClass_802EB27C* self) {
    s32 id;
    BOOL result = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        id = self->unk_0x24C[i];
        if (id >= 0) {
            void* obj = fn_801F666C(fn_801F856C(), id);
            UnkActor_802EB27C* actor = obj;

            if (actor != NULL && fn_801597B8(actor) == 3) {
                fn_801597C0(actor);
                result = TRUE;
            }
        }
    }
    return result;
}
