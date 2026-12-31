// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorGroup {
    /* 0x0 */ u16 flags; /* requests, cleared once passed on to the actors */
    /* 0x4 */ s32 count;
    /* 0x8 */ s32 ids[1]; /* actor ids, real length unknown */
} UnkActorGroup;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_8021D734(UnkActor* self);
void fn_8021D764(UnkActor* self);

void fn_8021F130(UnkActorGroup* self) {
    UnkActor* actor;
    s32 i;

    if (self->count > 0 && (self->flags & 3)) {
        for (i = 0; i < self->count; i++) {
            void* obj = fn_801F666C(fn_801F856C(), self->ids[i]);

            actor = obj;
            if (actor != NULL) {
                if (self->flags & 1) {
                    fn_8021D764(actor);
                }
                if (self->flags & 2) {
                    fn_8021D734(actor);
                }
            }
        }
        self->flags &= ~3;
    }
}
