// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80203594 {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkStruct_80203594; /* built by fn_80203594 */

typedef struct UnkActor_80203520 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x270]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x274 */ UnkStruct_80203594 unk_0x274[5];
    /* 0x2EC */ UnkStruct_80203594 unk_0x2EC[5];
} UnkActor_80203520;

extern void* lbl_804A0738[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_80203594(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80203520* fn_80203520(UnkActor_80203520* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A0738;
    fn_80066FFC(self->unk_0x274, fn_80203594, NULL, sizeof(UnkStruct_80203594), 5);
    fn_80066FFC(self->unk_0x2EC, fn_80203594, NULL, sizeof(UnkStruct_80203594), 5);
    return self;
}
