// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct QueueEntry {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} QueueEntry;

typedef struct Queue {
    /* 0x000 */ QueueEntry entries[32];
} Queue; // size 0x100

static Queue lbl_804B2550;
static Queue lbl_804B2650;
static Queue lbl_804B2750;

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_8002C54C(QueueEntry* self);

// Static initialiser: constructs the entries of the three queues.
void fn_8002C4CC(void) {
    fn_80066FFC(lbl_804B2550.entries, fn_8002C54C, NULL, sizeof(QueueEntry), 32);
    fn_80066FFC(lbl_804B2650.entries, fn_8002C54C, NULL, sizeof(QueueEntry), 32);
    fn_80066FFC(lbl_804B2750.entries, fn_8002C54C, NULL, sizeof(QueueEntry), 32);
}
__declspec(section ".ctors") extern void (*const fn_8002C4CC_reference)(void) = fn_8002C4CC;
