/* imports.c: the names and argument sizes of the functions the program takes from two libraries that today's Windows SDK has
   no import library for. lib.exe reads them from here to make one (CMakeLists.txt); nothing of this gets into the program. */
#pragma warning(disable : 4100)
int __stdcall DirectInputCreateA(void *instance, int version, void *input, void *outer) { return 0; }
int __stdcall IFCreateEffects(void *project, void *name, void *count) { return 0; }
int __stdcall IFReleaseEffects(void *project, void *effects) { return 0; }
int __stdcall IFReleaseProject(void *project) { return 0; }
int __stdcall IFLoadProjectFile(void *name, void *device) { return 0; }
