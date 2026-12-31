// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

/* What fn_8019DC5C remembers of the actors it replaces, by actor index */
typedef struct UnkStruct_804C1E30 {
    /* 0x0000 */ UnkVec3f mPos[1024];
    /* 0x3000 */ s32 mType[1024];
    /* 0x4000 */ u8 mActive[1024];
} UnkStruct_804C1E30; // size 0x4400

typedef struct UnkActor_8019DF7C {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mState;
    /* 0x23C */ s32 mTimers[3];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ void* unk_0x260[2];
} UnkActor_8019DF7C;

extern UnkStruct_804C1E30 lbl_804C1E30;
extern u8 lbl_8053ABB0;
extern void* lbl_8053AD70;
extern const f32 lbl_8053E440; /* 0.0f */

void fn_8037AE00(void* self);

