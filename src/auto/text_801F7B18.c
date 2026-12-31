// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SlotTable SlotTable;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131A8];
    /* 0x131A8 */ s32 unk_0x131A8[4]; /* actor id per player, -1 if none */
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ s32 mType; /* four character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

UnkScene* fn_802D6A9C(void);
void fn_802D39B8(UnkScene* self, s32 index, s32 value);
u8 fn_8023EBB8(s32 index);
s32 fn_8023EF50(s32 index);
SlotTable* fn_80204638(void);
void fn_802048F4(SlotTable* self);
