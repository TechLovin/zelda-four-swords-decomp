// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_80131D98 UnkActor_80131D98;

typedef struct UnkActorVtbl_80131D98 {
    u8 pad_0x0[0x60];
    u8 (*unk_0x60)(UnkActor_80131D98* self);
} UnkActorVtbl_80131D98;

struct UnkActor_80131D98 {
    UnkActorVtbl_80131D98* mVtbl; // 0x0
    u8 pad_0x4[0x1A0 - 0x4];
    u32 mType; // 0x1A0
};

void* fn_801F856C(void);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F666C(void* manager, s32 id);

