/* What the sources call and the program's own runtime does not have under that name: the original compiler wrote these in
   place, today's calls them. */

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
