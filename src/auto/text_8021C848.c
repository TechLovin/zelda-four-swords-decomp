/* Functions from 0x8021C848 to 0x8021CBC0, found by decomp-toolkit. */
#include "common.h"

/* Steps through one of three frame sequences: 1, 7 or 2 frames long, in four variants each. */
typedef struct UnkStruct_8021CBA0 {
    /* 0x00 */ s32 unk_0x00; /* sequence type, 0-2 */
    /* 0x04 */ s32 unk_0x04; /* current value from the sequence */
    /* 0x08 */ s32 unk_0x08; /* frame index */
    /* 0x0C */ s32 unk_0x0C; /* time spent on this frame */
    /* 0x10 */ s32 unk_0x10; /* variant, 0-3 */
    /* 0x14 */ u8 unk_0x14;  /* finished */
} UnkStruct_8021CBA0;

typedef struct UnkStruct_8046A688 {
    /* 0x00 */ s32 unk_0x00[7];    /* frame durations of type 1 */
    /* 0x1C */ s32 unk_0x1C[4][1]; /* type 0 */
    /* 0x2C */ s32 unk_0x2C[4][7]; /* type 1 */
    /* 0x9C */ s32 unk_0x9C[4][2]; /* type 2 */
} UnkStruct_8046A688;

extern const UnkStruct_8046A688 lbl_8046A688;
extern const s32 lbl_8053FD20[1]; /* frame durations of type 0 */
extern const s32 lbl_8053FD24[2]; /* frame durations of type 2 */

static inline s32 getFrameValue(const UnkStruct_8021CBA0* self) {
    s32 value = 0;

    switch (self->unk_0x00) {
    case 0:
        value = lbl_8046A688.unk_0x1C[self->unk_0x10][self->unk_0x08];
        break;
    case 1:
        value = lbl_8046A688.unk_0x2C[self->unk_0x10][self->unk_0x08];
        break;
    case 2:
        value = lbl_8046A688.unk_0x9C[self->unk_0x10][self->unk_0x08];
        break;
    }
    return value;
}
