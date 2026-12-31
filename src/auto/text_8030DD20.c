// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkStruct_8030DD20 {
    /* 0x00 */ u8 unk_0x0[0x74];
    /* 0x74 */ Mtx unk_0x74;
} UnkStruct_8030DD20;

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab); /* PSMTXConcat */
void fn_8005FDF4(const Mtx mtx, u32 id);            /* GXLoadPosMtxImm */
void fn_8005FE44(const Mtx mtx, u32 id);            /* GXLoadNrmMtxImm */
void fn_8005FE94(u32 id);                           /* GXSetCurrentMtx */

void fn_8030DD20(UnkStruct_8030DD20* self, const Mtx mtx) {
    Mtx drawMtx;

    fn_800468F8(self->unk_0x74, mtx, drawMtx);
    fn_8005FE94(0x1B); /* GX_PNMTX9 */
    fn_8005FDF4(drawMtx, 0x1B);
    fn_8005FE44(drawMtx, 0x1B);
}
