/* The original compiler wrote these functions in place, with the processor's own instructions; today's calls them. Today's
   runtime has functions of these names too, but their results can differ in the last digit. */

#pragma function(tan, atan, atan2, abs)
double __cdecl tan(double x)
{
    __asm fld x
    __asm fptan
    __asm fstp st(0)
}

double __cdecl atan(double x)
{
    __asm fld x
    __asm fld1
    __asm fpatan
}

double __cdecl atan2(double y, double x)
{
    __asm fld y
    __asm fld x
    __asm fpatan
}

int __cdecl abs(int x)
{
    return x < 0 ? -x : x;
}

long __cdecl lrint(double x)
{
    long n;
    __asm fld x
    __asm fistp n
    return n;
}

long __cdecl lrintf(float x)
{
    long n;
    __asm fld x
    __asm fistp n
    return n;
}
