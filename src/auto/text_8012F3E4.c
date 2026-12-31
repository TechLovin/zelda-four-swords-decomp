// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_8012F3E4 {
    u8 pad_0x0[0x1A0];
    u32 unk_0x1A0;  /* four-character actor type */
} UnkActor_8012F3E4;

typedef struct UnkActorList_8012F3E4 {
    s32 count;
    s32 ids[1];
} UnkActorList_8012F3E4;

static inline s32 getCount(const UnkActorList_8012F3E4* list) {
    return list->count;
}

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
u8 fn_8012F008(UnkActor_8012F3E4* actor);
u8 fn_8012F3E4(UnkActorList_8012F3E4* list) {
    s32 count = list->count;
    s32 i;

    if (count <= 0) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        UnkActor_8012F3E4* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

        if (actor == NULL) {
            return FALSE;
        }
        if (actor->unk_0x1A0 != 'IFCK') {
            return FALSE;
        }
        if (!fn_8012F008(actor)) {
            return FALSE;
        }
    }
    return TRUE;
}
