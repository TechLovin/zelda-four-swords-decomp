// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_801D7730 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_801D7730;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void dtor_80084580(void* ptr); /* operator delete */

/* same body as fn_801D7638 */
static inline void clearActorFlags(s32* ids) {
    s32 id;
    s32 i;

    for (i = 0; i < 16; i++) {
        id = ids[i];
        if (id >= 0) {
            UnkActor_801D7730* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
        }
    }
}

s32* dtor_801D7730(s32* ids, s16 shouldDelete) {
    s32 id;
    s32 i;

    if (ids != NULL) {
        for (i = 0; i < 16; i++) {
            id = ids[i];
            if (id >= 0) {
                UnkActor_801D7730* actor = fn_801F666C(fn_801F856C(), id);

                if (actor != NULL) {
                    actor->unk_0x11C = 0;
                }
            }
        }

        if (shouldDelete > 0) {
            dtor_80084580(ids);
        }
    }
    return ids;
}
