/* icon.c: copies the icon and the version record of the original program into a resource file for the linker.

     icon PROGRAM OUT

   PROGRAM is your own copy of "Rogue Squadron.EXE"; it is only read. CMakeLists.txt builds this and runs it. */
#include <windows.h>
#include <stdio.h>

static const struct { WORD type, name; } wanted[] = { { 3, 1 }, { 3, 2 }, { 14, 101 }, { 16, 1 } };   /* two sizes of the icon, the
                                                                                    list of its sizes, the version record */

static void put_resource(FILE *f, WORD type, WORD name, const void *data, DWORD size)
{
    struct { DWORD size, header_size; WORD type_id, type, name_id, name; DWORD version; WORD flags, language; DWORD other[2]; }
        header = { size, sizeof header, 0xffff, type, 0xffff, name, 0, type != 0 ? 0x30 : 0, type != 0 ? 0x409 : 0 };

    fwrite(&header, sizeof header, 1, f);
    fwrite(data, 1, size, f);
    fwrite("\0\0", 1, (0 - size) & 3, f);
}

int main(int argc, char **argv)
{
    HMODULE program;
    HRSRC found;
    FILE *f;

    if (argc != 3) {
        fputs("icon PROGRAM OUT\n", stderr);
        return 2;
    }
    program = LoadLibraryExA(argv[1], NULL, LOAD_LIBRARY_AS_DATAFILE);
    if (program == NULL) {
        fprintf(stderr, "error: %s cannot be read\n", argv[1]);
        return 1;
    }
    f = fopen(argv[2], "wb");
    if (f == NULL) {
        fprintf(stderr, "error: %s cannot be written\n", argv[2]);
        return 1;
    }
    put_resource(f, 0, 0, NULL, 0);             /* every resource file starts with an empty one */
    for (int i = 0; i < ARRAYSIZE(wanted); i++) {
        found = FindResourceA(program, MAKEINTRESOURCEA(wanted[i].name), MAKEINTRESOURCEA(wanted[i].type));
        if (found == NULL) {
            fprintf(stderr, "error: %s is not Rogue Squadron.EXE: it has no resource %d of type %d\n", argv[1], wanted[i].name,
                    wanted[i].type);
            return 1;
        }
        put_resource(f, wanted[i].type, wanted[i].name, LockResource(LoadResource(program, found)), SizeofResource(program, found));
    }
    return fclose(f) != 0;
}
