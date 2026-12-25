#include "rs3d_decls.h"

/* obj@0x5690d0: turns a hal_matrix by a quaternion; the rotation is applied after what the matrix did
   before, so its position turns too. */

/* Rotates the matrix m by the quaternion q, applied after it: m = R(q) * m. */
void __fastcall hal_mtx_RotateQuat(hal_matrix *m, hal_quat *q)
{
    hal_matrix rot;

    hal_mtx_SetRotateQuat(q, &rot);
    hal_mtx_Multiply(&rot, m, m);
}
