// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    u8 unk_0x0[0x131DF];
    u8 unk_0x131DF[1];
} UnkStruct_802D6A9C;


UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_802D39FC(UnkStruct_802D6A9C* self);
void fn_801FF674(void) {
    fn_802D39FC(fn_802D6A9C());
}
