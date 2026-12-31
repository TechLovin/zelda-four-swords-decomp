// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActorRef {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 actorId;
} UnkActorRef;

#pragma exceptions on
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801DC264(void* actor);
s32 fn_801DAD2C(UnkActorRef* ref) {
    s32 id = ref->actorId;
    s32 alpha = 0;

    if (id >= 0) {
        void* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            alpha = fn_801DC264(actor);
        }
    }
    return alpha;
}
