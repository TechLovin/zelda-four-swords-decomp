// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkActor_80248FF0 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_80248FF0;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xCFE];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0x0CFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0x0D64[0x1178 - 0xD64];
    /* 0x1178 */ s32 unk_0x1178;
    /* 0x117C */ u8 unk_0x117C[0x11F0 - 0x117C];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x121F - 0x11F4];
    /* 0x121F */ u8 unk_0x121F;
    /* 0x1220 */ u8 unk_0x1220[0x1230 - 0x1220];
    /* 0x1230 */ s32 unk_0x1230; /* actor id, -1 if none */
    /* 0x1234 */ u8 unk_0x1234[0x1244 - 0x1234];
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
    /* 0x124E */ u8 unk_0x124E[0x1388 - 0x124E];
    /* 0x1388 */ JPABaseEmitter* unk_0x1388;
} UnkPlayer;

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_80248004(UnkPlayer* player, s32 arg1, u8 arg2);
u8 fn_80251BFC(UnkPlayer* player, s32 state);
u8 fn_80270C88(UnkPlayer* player);

static inline u8 setNextState(UnkPlayer* player, s32 state) {
    if (!fn_80251BFC(player, state)) {
        return FALSE;
    }
    player->unk_0x1244 = state;
    player->unk_0x124C = 1;
    player->unk_0x124D = 1;
    if (player->unk_0xD60 < 0 && player->unk_0xCFE == 1 && player->unk_0x1244 != 0) {
        player->unk_0xCFE = 0;
    }
    return TRUE;
}

/* same as fn_80248FF0 */
static inline void releaseActor(UnkPlayer* player) {
    UnkActor_80248FF0* actor = fn_801F666C(fn_801F856C(), player->unk_0x1230);
    if (actor != NULL) {
        actor->unk_0x11C = 0;
        player->unk_0x1230 = -1;
    } else if (player->unk_0x121F == 1) {
        player->unk_0x121F = 0;
        if (player->unk_0x11F0 < 5) {
            player->unk_0x11F0 = 5;
        }
    }
}

static inline void deleteEmitter(UnkPlayer* player) {
    if (player->unk_0x1388 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1388);
        player->unk_0x1388 = NULL;
    }
}

u8 fn_8024B108(UnkPlayer* player, s32 arg1) {
    if (fn_80270C88(player)) {
        return FALSE;
    }
    if (setNextState(player, 0x49)) {
        player->unk_0x1178 = arg1;
        releaseActor(player);
        fn_80248004(player, 4, 0);
        deleteEmitter(player);
        return TRUE;
    }
    return FALSE;
}
