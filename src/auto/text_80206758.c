// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SlotTable SlotTable;

typedef struct UnkMember_80206758 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_80206758;

typedef struct UnkObject_80206758 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_80206758 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0xC0];
    /* 0x358 */ void* unk_0x358;
} UnkObject_80206758;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A46F4[]; /* vtable */
extern u8 lbl_804A5A30[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
SlotTable* fn_80204638(void);
void fn_802049E0(SlotTable* table, UnkObject_80206758* actor);
