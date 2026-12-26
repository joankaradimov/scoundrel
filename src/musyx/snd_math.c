#include "rs3d_decls.h"

/* The vector and matrix arithmetic of MusyX's 3D sound. The module keeps no state. MakeListenerMatrix
   builds a listener's matrix with it when a listener is added or updated, and CalcEmitter uses it to
   find an emitter's distance from a listener and its direction as the listener hears it.

   A vector is three floats: x, y, z. A matrix is twelve: the three rows of its 3x3 part (0 to 8),
   then the translation (9 to 11). */

/* Transforms the vector vec by mat, translation included, into out. out must not be vec, whose
   members are read again after the first result is stored. */
void __fastcall salApplyMatrix(float *mat, float *vec, float *out)
{
    out[0] = mat[0] * vec[0] + mat[1] * vec[1] + mat[2] * vec[2] + mat[9];
    out[1] = mat[3] * vec[0] + mat[4] * vec[1] + mat[5] * vec[2] + mat[10];
    out[2] = mat[6] * vec[0] + mat[7] * vec[1] + mat[8] * vec[2] + mat[11];
}

/* Scales vec to length 1 in place and returns the length it had. A vector of length 0 is not caught:
   its members are divided by 0. */
float __fastcall salNormalizeVector(float *vec)
{
    float length = sndSqrt(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);

    vec[0] /= length;
    vec[1] /= length;
    vec[2] /= length;
    return length;
}

/* Stores the cross product a x b in out, which must be neither a nor b. */
void __fastcall salCrossProduct(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

/* Stores the inverse of mat in out, which must not be mat: the adjugate of the 3x3 part over its
   determinant, and the translation taken through that and negated. A determinant of 0 is not caught:
   the division by it goes into every member of out. */
void __fastcall salInvertMatrix(float *out, float *mat)
{
    /* the cofactors of the 3x3 part's first row */
    float cofactor0;
    float cofactor1;
    float cofactor2;
    float invDet; /* 1 / determinant */

    cofactor0 = mat[4] * mat[8] - mat[7] * mat[5];
    cofactor1 = -(mat[3] * mat[8] - mat[6] * mat[5]);
    cofactor2 = mat[3] * mat[7] - mat[6] * mat[4];
    invDet = 1.0f / (cofactor0 * mat[0] + cofactor1 * mat[1] + cofactor2 * mat[2]);

    out[0] = invDet * cofactor0;
    out[3] = invDet * cofactor1;
    out[6] = invDet * cofactor2;
    out[1] = -invDet * (mat[1] * mat[8] - mat[7] * mat[2]);
    out[4] = (mat[0] * mat[8] - mat[6] * mat[2]) * invDet;
    out[7] = -invDet * (mat[0] * mat[7] - mat[6] * mat[1]);
    out[2] = (mat[1] * mat[5] - mat[4] * mat[2]) * invDet;
    out[5] = -invDet * (mat[0] * mat[5] - mat[3] * mat[2]);
    out[8] = (mat[0] * mat[4] - mat[3] * mat[1]) * invDet;

    out[9] = -mat[9] * out[0] - mat[10] * out[1] - mat[11] * out[2];
    out[10] = -mat[9] * out[3] - mat[10] * out[4] - mat[11] * out[5];
    out[11] = -mat[9] * out[6] - mat[10] * out[7] - mat[11] * out[8];
}

/* Returns the square root of x in single precision. */
float __cdecl sndSqrt(float x)
{
    float root;

    root = (float)sqrt(x);
    return root;
}
