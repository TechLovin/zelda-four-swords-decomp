// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct UnkActor UnkActor;
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2DB4(UnkActor* self, u32 id, u32 excludeId, u32* excludeIds);
u8 fn_801F37AC(UnkActor* self, s32 damage, f32* pos, s32 arg3, s32 type, s32 attacker);
f32* fn_8023E724(s32 player); /* the player's position */
s32 fn_8023B6CC(s32 player);

/* fn_801F2FAC, inlined */
static inline BOOL checkPlayerHits(UnkActor* self) {
    s32 type;
    u8 result = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == fn_801F285C(self, NULL, &type, 1, i)) {
            result |= fn_801F37AC(self, fn_8023B6CC(i), fn_8023E724(i), 0, type, i);
        }
    }
    return result;
}

u8 fn_801F305C(UnkActor* self) {
    s32 type;
    u8 hit;
    s32 i;
    u8 result = FALSE;

    for (i = 0; i < 4; i++) {
        if (i == fn_801F285C(self, NULL, &type, 1, i)) {
            result |= fn_801F37AC(self, fn_8023B6CC(i), fn_8023E724(i), 0, type, i);
        }
    }
    hit = result;
    if (!hit) {
        hit = fn_801F2DB4(self, 'NULL', 'NULL', NULL);
    }
    return hit;
}
