// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x94 - 0x70];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x2A8 - 0x96];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkActor;

extern const f32 lbl_8053F964; /* 0.0f */

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
/* returns the index of the player touching the actor, or -1 */
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void* fn_8023E724(s32 player); /* the player's position */
s32 fn_8023B6CC(s32 player);
void fn_80207830(void* self, u16 index, s32 player, s32 arg3, void* pos, s32 arg5);

#pragma exceptions on
