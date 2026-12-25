/* The short names of the basic types. */
#pragma once

typedef char string;
typedef char TerminatedCString;
typedef unsigned char uchar;
typedef unsigned char byte;
typedef unsigned char bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef signed char sbyte;
typedef signed char schar;
typedef unsigned short ushort;
typedef unsigned short word;
typedef unsigned short undefined2;
typedef unsigned short wchar16;
typedef unsigned short unicode;
typedef unsigned short TerminatedUnicode;
typedef unsigned short wchar_t;
typedef unsigned int uint;
typedef unsigned int ulong;
typedef unsigned int dword;
typedef unsigned int undefined4;
typedef unsigned int IBO32;
typedef unsigned int ImageBaseOffset32;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned long long qword;
typedef unsigned long long undefined8;
typedef double longdouble;
typedef void * pointer;
typedef unsigned short pointer16;
typedef void * pointer32;
typedef unsigned long long pointer64;
typedef struct { unsigned char b[3]; } undefined3;
typedef struct { unsigned char b[5]; } undefined5;
typedef struct { unsigned char b[6]; } undefined6;
typedef struct { unsigned char b[7]; } undefined7;
typedef struct { unsigned char b[10]; } float10;

_Static_assert(sizeof(void *) == 4, "the program's void * is 4 bytes");
_Static_assert(sizeof(short) == 2, "the program's short is 2 bytes");
_Static_assert(sizeof(int) == 4, "the program's int is 4 bytes");
_Static_assert(sizeof(long) == 4, "the program's long is 4 bytes");
_Static_assert(sizeof(long long) == 8, "the program's long long is 8 bytes");
_Static_assert(sizeof(float) == 4, "the program's float is 4 bytes");
_Static_assert(sizeof(double) == 8, "the program's double is 8 bytes");

#ifndef va_start
#define va_start(ap, v) ((ap) = (va_list)&(v) + ((sizeof(v) + 3) & ~3u))
#endif
#ifndef va_arg
#define va_arg(ap, t) (*(t *)(((ap) += (sizeof(t) + 3) & ~3u) - ((sizeof(t) + 3) & ~3u)))
#endif
#ifndef va_end
#define va_end(ap) ((ap) = (va_list)0)
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef true
#define true 1
#define false 0
#endif
#ifndef offsetof
#define offsetof(t, m) ((unsigned int)&(((t *)0)->m))
#endif
#define RS3D_OFFSETOF(t, m) offsetof(t, m)
#define RS3D_CHECK_SIZE(t, n) _Static_assert(sizeof(t) == (n), #t " is " #n " bytes")
#define RS3D_CHECK_OFFSET(t, m, n) _Static_assert(RS3D_OFFSETOF(t, m) == (n), #t "." #m " at " #n)
