// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct QueueEntry {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} QueueEntry;
typedef struct Queue {
    /* 0x000 */ QueueEntry entries[32];
} Queue;


static Queue lbl_80536C50;
void fn_800BA544(Queue* queue);
void fn_800BB5F0(void) {
    fn_800BA544(&lbl_80536C50);
}
