// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkEntry_804CA358 {
    /* 0x00 */ u8 unk_0x0[0x78];
} UnkEntry_804CA358; /* size 0x78 */

typedef struct UnkStruct_804CA358 {
    /* 0x00 */ UnkEntry_804CA358 mEntries[2];
    /* 0xF0 */ u8 mCurrent;
} UnkStruct_804CA358;

typedef struct UnkActor_801E773C {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x198 - 0x94];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x2AC - 0x19C];
    /* 0x2AC */ s32 unk_0x2AC;
} UnkActor_801E773C;

UnkStruct_804CA358* fn_801E9AFC(void);
s32 fn_801EA6D8(UnkEntry_804CA358* entry, u8 id, s32 actorId);

#pragma exceptions on
void fn_801E773C(UnkActor_801E773C* self) {
    u32 id = self->unk_0x90 >> 24;
    s32 actorId = self->unk_0x198;
    UnkStruct_804CA358* table = fn_801E9AFC();

    self->unk_0x2AC = fn_801EA6D8(&table->mEntries[table->mCurrent], id, actorId);
}
#pragma exceptions reset
