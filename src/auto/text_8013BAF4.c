// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013DB2C UnkStruct_8013DB2C;

typedef struct UnkStruct_8013BAF4 {
    u8 unk_0x0[0x28];
    UnkStruct_8013DB2C* unk_0x28;
} UnkStruct_8013BAF4;

void fn_8013DB2C(UnkStruct_8013DB2C* arg0);

void fn_8013BAF4(UnkStruct_8013BAF4* arg0) {
    fn_8013DB2C(arg0->unk_0x28);
}
