// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

void fn_8025F698(UnkActor* self, u8 arg1);
u8 fn_80251AEC(UnkActor* self, s32 arg1);

u8 fn_8026000C(UnkActor* self) {
    fn_8025F698(self, 0);
    return fn_80251AEC(self, 0);
}
