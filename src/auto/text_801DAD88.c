// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_801D8400(void* self);
void fn_801DAD88(s32* actorId) {
    s32 id = *actorId;

    if (id >= 0) {
        void* obj = fn_801F666C(fn_801F856C(), id);

        if (obj != NULL) {
            fn_801D8400(obj);
        }
    }
}
