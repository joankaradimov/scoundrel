#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* LecShare: the registry the modules of INSANE, Sweet and the front end find each other through. A module
   registers interfaces (tables of functions) under names of the form "KEY=provider", and another one
   subscribes to a key; which provider it gets is decided by the overriding configuration, then the
   subscriber's own, then the default one, and else it is the first one registered. An interface under the
   key LECMODULE holds a module's own start and stop functions, which LecShare_Startup calls in the order of
   registration and LecShare_Shutdown in reverse. main and fett_main set it up with the table of modules
   fett_lecshare_modules; they take it down again when the front end ends, or fett_lecshare_cleanup does. */

/* The smaller of two values; like the code, it evaluates the one it returns twice (a second strlen call). */
#ifndef LECSHARE_MIN
#define LECSHARE_MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

/* A blank to the config parser: a space or a control character other than DEL. Every load is MOVSX (char is
   signed), so a byte above 0x7f is blank by the first test, and the second test never holds. */
#ifndef LECSHARE_IS_BLANK
#define LECSHARE_IS_BLANK(c) ((c) < 0x21 || (c) > 0x7f)
#endif

/* A separator between the items of a config list: a blank, ',' or ';'. */
#ifndef LECSHARE_IS_SEPARATOR
#define LECSHARE_IS_SEPARATOR(c) (LECSHARE_IS_BLANK(c) || (c) == ',' || (c) == ';')
#endif

/* Sets the log hook, clears the registry, calls every module's register function with the
   service table and its config, and returns the table. */
LecShare_ServiceTable * __cdecl LecShare_Initialize(LecShare_PrintfFnPtr printf_fn, LecShare_ModuleEntry *modules,
                                                    char *default_config, char *override_config)
{
    LecShare_ModuleEntry *module;

    if (printf_fn != NULL) {
        LecShare_Services.Printf = printf_fn;
    }
    LecShare_InitRegistry(default_config, override_config);
    /* note: LecShare_InitRegistry has just cleared the whole registry; both stores repeat it. */
    LecShare_State.Initialized = 0;
    LecShare_State.Cursor = NULL;
    module = modules;
    if (module != NULL) {
        while (module->Register != NULL) {
            module->Register(&LecShare_Services, module->Config);
            module++;
        }
    }
    LecShare_State.Initialized = 1;
    return &LecShare_Services;
}

/* Calls the Unregister function of every registered LECMODULE interface, newest first. */
int __cdecl LecShare_Terminate(void)
{
    uint left;
    LecShare_Entry *entry;

    left = LecShare_State.NumEntries;
    entry = &LecShare_State.Entries[left];
    /* each turn steps back one entry, then counts down */
    while (--entry, left-- != 0) {
        if (entry->Name != NULL) {
            if ((int)strlen("LECMODULE") == LecShare_GetKeyLength(entry->Name)) {
                if (LecShare_StrNCmpI("LECMODULE", entry->Name, LecShare_GetKeyLength(entry->Name)) == 0
                    && ((LecShare_ModuleInterface *)entry->Interface)->Unregister != NULL) {
                    ((LecShare_ModuleInterface *)entry->Interface)->Unregister();
                }
            }
        }
    }
    return 0;
}

/* Calls the Startup function of every LECMODULE interface in registration order; on the first
   failure prints the module, shuts the started ones down and returns the error. */
int __cdecl LecShare_Startup(void)
{
    uint left;
    LecShare_Entry *entry;
    int err;

    left = LecShare_State.NumEntries;
    entry = LecShare_State.Entries;
    err = 0;
    LecShare_State.LastStarted = NULL;
    while (left-- != 0) {
        if (entry->Name != NULL) {
            if ((int)strlen("LECMODULE") == LecShare_GetKeyLength(entry->Name)) {
                if (LecShare_StrNCmpI("LECMODULE", entry->Name, LecShare_GetKeyLength(entry->Name)) == 0) {
                    if (((LecShare_ModuleInterface *)entry->Interface)->Startup != NULL) {
                        err = ((LecShare_ModuleInterface *)entry->Interface)->Startup();
                        if (err != 0) {
                            if (LecShare_Services.Printf != NULL) {
                                LecShare_Services.Printf("LecShare_Startup: Failed with module %s.", entry->Name);
                            }
                            LecShare_Shutdown();
                            return err;
                        }
                        LecShare_State.LastStarted = entry;
                    } else {
                        LecShare_State.LastStarted = entry;
                    }
                }
            }
        }
        entry++;
    }
    return err;
}

/* Calls the Shutdown function of every LECMODULE interface from the last started one back to
   the first entry; returns 1 when none was started (LastStarted NULL), else 0. It first moves LastStarted
   one entry on and leaves it there. */
int __cdecl LecShare_Shutdown(void)
{
    int err;
    LecShare_Entry *entry;
    int left;

    err = 0;
    if (LecShare_State.LastStarted == NULL) {
        return 1;
    }
    /* note: the registry's own LastStarted moves one entry on and stays there, so a second call starts
       one entry further up. */
    LecShare_State.LastStarted++;
    entry = LecShare_State.LastStarted;
    left = entry - LecShare_State.Entries;
    /* each turn steps back one entry, then counts down */
    while (--entry, left-- != 0) {
        if (entry->Name != NULL) {
            if ((int)strlen("LECMODULE") == LecShare_GetKeyLength(entry->Name)) {
                if (LecShare_StrNCmpI("LECMODULE", entry->Name, LecShare_GetKeyLength(entry->Name)) == 0
                    && ((LecShare_ModuleInterface *)entry->Interface)->Shutdown != NULL) {
                    ((LecShare_ModuleInterface *)entry->Interface)->Shutdown();
                }
            }
        }
    }
    return err;
}

/* Loads a DLL and, if proc_name is given and found, calls that export like a module register
   function with the service table and config; returns the module handle. */
HMODULE __cdecl LecShare_LoadLibrary(char *file_name, char *proc_name, char *config)
{
    HMODULE module;
    LecShare_ModuleRegisterFnPtr register_fn;

    module = LoadLibraryA(file_name);
    if (module == NULL) {
        return NULL;
    }
    if (proc_name != NULL) {
        register_fn = (LecShare_ModuleRegisterFnPtr)LecShare_GetProcAddress(module, proc_name);
        if (register_fn != NULL) {
            register_fn(&LecShare_Services, config);
        }
    }
    return module;
}

/* FreeLibrary wrapper. */
void __cdecl LecShare_FreeLibrary(HMODULE module)
{
    FreeLibrary(module);
}

/* GetProcAddress wrapper. */
FARPROC __cdecl LecShare_GetProcAddress(HMODULE module, char *proc_name)
{
    return GetProcAddress(module, proc_name);
}

/* Loads every DLL of a NULL-terminated LecShare_Library list and stores the handles. */
void __cdecl LecShare_LoadLibraries(LecShare_Library *list)
{
    while (list->FileName != NULL) {
        list->Module = LecShare_LoadLibrary(list->FileName, list->ProcName, list->Config);
        list++;
    }
}

/* Frees every loaded DLL of a LecShare_Library list. */
void __cdecl LecShare_FreeLibraries(LecShare_Library *list)
{
    while (list->FileName != NULL) {
        if (list->Module != NULL) {
            LecShare_FreeLibrary(list->Module);
        }
        list++;
    }
}

/* Clears the module registry and stores the fallback and overriding config strings. */
void __cdecl LecShare_InitRegistry(char *default_config, char *override_config)
{
    memset(&LecShare_State, 0, sizeof(LecShare_State));
    LecShare_State.DefaultConfig = default_config;
    LecShare_State.OverrideConfig = override_config;
}

/* Registers an interface under a "KEY=provider" name (whitespace stripped in place), reusing a
   free entry; returns 0, or 1 when all 512 entries are used. */
int __cdecl LecShare_Register(char *name, void *iface)
{
    uint left;
    LecShare_Entry *entry;

    left = LecShare_State.NumEntries;
    entry = &LecShare_State.Entries[left];
    LecShare_State.Cursor = NULL;
    LecShare_StripSpaces(name);
    /* a free entry, newest first */
    while (--entry, left-- != 0) {
        if (entry->Name == NULL) {
            entry->Name = name;
            entry->Interface = iface;
            entry->RefCount = 0;
            return 0;
        }
    }
    if (LecShare_State.NumEntries >= 512) {   /* the count of LecShare_State.Entries */
        return 1;
    }
    entry = &LecShare_State.Entries[LecShare_State.NumEntries];
    LecShare_State.NumEntries++;
    entry->Name = name;
    entry->Interface = iface;
    entry->RefCount = 0;
    return 0;
}

/* Removes the entry registered under name (case-insensitive) and returns its subscriber count,
   or 1 when no entry matches. */
int __cdecl LecShare_Unregister(char *name)
{
    uint left;
    LecShare_Entry *entry;
    int ref_count;

    left = LecShare_State.NumEntries;
    entry = &LecShare_State.Entries[left];
    ref_count = 0;
    LecShare_State.Cursor = NULL;
    LecShare_StripSpaces(name);
    /* each turn steps back one entry, then counts down */
    while (--entry, left-- != 0) {
        if (entry->Name != NULL && LecShare_StrCmpI(entry->Name, name) == 0) {
            ref_count = entry->RefCount;
            memset(entry, 0, sizeof(LecShare_Entry));
            /* note: a subscriber count of 1 reads the same as no entry found. */
            return ref_count;
        }
    }
    return 1;
}

/* Finds the provider of a service ("KEY" or "KEY.use") from the override, caller and default
   configs, else the first registered provider of that key, increments its subscriber count and returns
   its interface. */
void * __cdecl LecShare_Subscribe(char *name, char *config)
{
    char *provider;
    int key_len;
    char key[100];
    int num_entries;
    LecShare_Entry *entry;

    provider = NULL;
    if (LecShare_State.Initialized == 0) {
        return NULL;
    }
    LecShare_State.Cursor = NULL;
    if (LecShare_State.OverrideConfig != NULL) {
        provider = LecShare_GetConfigValue(name, LecShare_State.OverrideConfig);
    }
    if (provider == NULL && config != NULL) {
        provider = LecShare_GetConfigValue(name, config);
    }
    if (provider == NULL && LecShare_State.DefaultConfig != NULL) {
        provider = LecShare_GetConfigValue(name, LecShare_State.DefaultConfig);
    }
    key_len = LecShare_GetKeyLength(name);
    /* note: neither this copy nor the two strcat calls below are bounded by the size of key. */
    strncpy(key, name, key_len);
    key[key_len] = '\0';
    if (provider == NULL) {
        num_entries = LecShare_GetNumEntries(key);
        if (num_entries == 0) {
            return NULL;
        }
        /* note: no terminator is stored after this copy. */
        strncpy(key, LecShare_GetEntry(key, 0), sizeof(key) - 1);
    } else {
        strcat(key, "=");
        strcat(key, provider);
    }
    entry = LecShare_FindEntry(key);
    if (entry != NULL) {
        entry->RefCount++;
        return entry->Interface;
    }
    return NULL;
}

/* Decrements the subscriber count of the entry whose interface is iface; returns 0, or 1 when
   none matches. */
int __cdecl LecShare_Unsubscribe(void *iface)
{
    uint left;
    LecShare_Entry *entry;

    left = LecShare_State.NumEntries;
    entry = &LecShare_State.Entries[left];
    LecShare_State.Cursor = NULL;
    /* each turn steps back one entry, then counts down */
    while (--entry, left-- != 0) {
        if (iface == entry->Interface) {
            entry->RefCount--;
            return 0;
        }
    }
    return 1;
}

/* Subscribes every record of a NULL-terminated list, trying the record's config, then the batch
   config, then none; prints and returns 1 at the first service it cannot get. */
int __cdecl LecShare_BatchSubscribe(LecShare_Subscription *list, char *config)
{
    LecShare_Subscription *subscription;

    subscription = list;
    while (subscription->Interface != NULL) {
        if (subscription->Config != NULL && *subscription->Config != '\0') {
            *subscription->Interface = LecShare_Subscribe(subscription->Name, subscription->Config);
        } else {
            *subscription->Interface = NULL;
        }
        if (*subscription->Interface == NULL && config != NULL && *config != '\0') {
            *subscription->Interface = LecShare_Subscribe(subscription->Name, config);
        }
        if (*subscription->Interface == NULL) {
            *subscription->Interface = LecShare_Subscribe(subscription->Name, NULL);
        }
        if (*subscription->Interface == NULL) {
            if (LecShare_Services.Printf != NULL) {
                LecShare_Services.Printf("LecShare:BatchSubscribe Couldn't subscribe to %s interface.",
                                         subscription->Name);
            }
            return 1;
        }
        subscription++;
    }
    return 0;
}

/* Unsubscribes every record of a list in reverse order and clears the stored pointers; prints
   and returns 1 on the first failure, 1 also for an empty list. */
int __cdecl LecShare_BatchUnsubscribe(LecShare_Subscription *list)
{
    LecShare_Subscription *subscription;
    int count;

    subscription = list;
    count = 0;
    /* note: an empty list fails, where LecShare_BatchSubscribe succeeds on one. */
    if (subscription->Interface == NULL) {
        return 1;
    }
    do {
        count++;
        subscription++;
    } while (subscription->Interface != NULL);
    /* each turn steps back one record, then counts down */
    while (--subscription, count-- != 0) {
        if (LecShare_Unsubscribe(*subscription->Interface) != 0) {
            if (LecShare_Services.Printf != NULL) {
                LecShare_Services.Printf("LecShare:BatchUnsubscribe Couldn't unsubscribe from %s interface.",
                                         subscription->Name);
            }
            return 1;
        }
        *subscription->Interface = NULL;
    }
    return 0;
}

/* The full name ("KEY=provider") of the index-th registered entry whose key is name (any key when name is NULL), from a cursor; NULL when out of range. */
char *__cdecl LecShare_GetEntry(char *name, int index)
{
    uint left;
    LecShare_Entry *entry;
    int step;
    int wanted_index;

    left = LecShare_State.NumEntries;
    step = 1;
    if (left == 0 || index < 0)
        return NULL;
    /* the cursor serves a call for the name it was set for (case-insensitive), or no name after no name */
    if (LecShare_State.Cursor != NULL
        && ((name == NULL && LecShare_CursorName[0] == '\0')
            || (name != NULL && LecShare_StrCmpI(name, LecShare_CursorName) == 0))) {
        if (index == LecShare_CursorIndex)
            return LecShare_State.Cursor->Name;
        if (index < LecShare_CursorIndex) {
            /* back from the cursor: left counts the entries before it */
            step = -1;
            left = LecShare_State.Cursor - LecShare_State.Entries;
            wanted_index = index;
            index = LecShare_CursorIndex - index - 1;
            LecShare_CursorIndex = wanted_index;
        } else {
            /* on from the cursor: left counts the entries after it */
            left -= LecShare_State.Cursor - LecShare_State.Entries + 1;
            wanted_index = index;
            index = index - LecShare_CursorIndex - 1;
            LecShare_CursorIndex = wanted_index;
        }
        entry = LecShare_State.Cursor + step;
    } else {
        entry = LecShare_State.Entries;
        LecShare_CursorIndex = index;
    }
    if (name != NULL) {
        strncpy(LecShare_CursorName, name, sizeof(LecShare_CursorName) - 1);
        LecShare_CursorName[sizeof(LecShare_CursorName) - 1] = '\0';
    } else {
        LecShare_CursorName[0] = '\0';
    }
    /* index counts the matching entries still to pass */
    while (left--) {
        if (entry->Name != NULL
            && (name == NULL
                || ((int)strlen(name) == LecShare_GetKeyLength(entry->Name)
                    && LecShare_StrNCmpI(name, entry->Name, LecShare_GetKeyLength(entry->Name)) == 0))) {
            if (index-- == 0) {
                LecShare_State.Cursor = entry;
                return entry->Name;
            }
        }
        entry += step;
    }
    LecShare_State.Cursor = NULL;
    return NULL;
}

/* Counts the registered entries whose key is name (all entries when name is NULL). */
int __cdecl LecShare_GetNumEntries(char *name)
{
    uint left;
    LecShare_Entry *entry;
    int count;

    left = LecShare_State.NumEntries;
    entry = LecShare_State.Entries + left;
    count = 0;
    /* from the last entry down: entry steps back before each test of left */
    while (entry--, left--) {
        if (entry->Name != NULL
            && (name == NULL
                || ((int)strlen(name) == LecShare_GetKeyLength(entry->Name)
                    && LecShare_StrNCmpI(name, entry->Name, LecShare_GetKeyLength(entry->Name)) == 0)))
            count++;
    }
    return count;
}

/* The entry whose full name equals name (case-insensitive), from the last slot down, or NULL; a cleared slot's NULL name is read too. */
LecShare_Entry *__cdecl LecShare_FindEntry(char *name)
{
    uint left;
    LecShare_Entry *entry;

    left = LecShare_State.NumEntries;
    entry = LecShare_State.Entries + left;
    while (entry--, left--) {
        /* note: no test for a NULL name, which LecShare_GetNumEntries and LecShare_Unregister make: a slot
           LecShare_Unregister cleared (memset to 0) hands LecShare_StrCmpI a NULL string, which it reads */
        if (LecShare_StrCmpI(entry->Name, name) == 0)
            return entry;
    }
    return NULL;
}

/* The value of name ("KEY" or "KEY.use") in a list of KEY=value items, cut out of a static copy: name's first item, else for KEY.use the last KEY item; or NULL. */
char *__cdecl LecShare_GetConfigValue(char *name, char *config)
{
    char *name_start;
    int key_ends;
    char *value;
    char *config_pos;
    char *name_pos;
    int fallback;

    name_start = name;
    value = NULL;
    fallback = 0;
    strncpy(LecShare_ConfigBuffer, config, LECSHARE_MIN(strlen(config), sizeof(LecShare_ConfigBuffer) - 1));
    LecShare_ConfigBuffer[LECSHARE_MIN(strlen(config), sizeof(LecShare_ConfigBuffer) - 1)] = '\0';
    config_pos = LecShare_ConfigBuffer;
    while (*config_pos != '\0') {
        /* the separators before an item */
        while (*config_pos != '\0' && LECSHARE_IS_SEPARATOR(*config_pos))
            config_pos++;
        /* the item's key against name, case-insensitive */
        name_pos = name_start;
        while (*config_pos != '\0' && *name_pos != '\0' && toupper(*name_pos) == toupper(*config_pos)) {
            config_pos++;
            name_pos++;
        }
        /* all of name matched and the key goes on with a '.': an item of a KEY.use, not of this name */
        if (*name_pos == '\0' && *config_pos == '.')
            name_pos = name_start;
        key_ends = (*config_pos == '\0' || LECSHARE_IS_BLANK(*config_pos) || *config_pos == '=');
        /* note: an item without '=' runs on to the next item's '=' */
        while (*config_pos != '\0' && *config_pos != '=')
            config_pos++;
        if (*config_pos == '\0')
            return value;
        /* past the '=' and the separators after it */
        config_pos++;
        while (*config_pos != '\0' && LECSHARE_IS_SEPARATOR(*config_pos))
            config_pos++;
        if (key_ends && *name_pos == '\0') {
            /* the key is name */
            value = config_pos;
        } else if (*name_pos == '.') {
            /* the key is name's part before its '.': the value until a KEY.use item, or a later KEY item, gives one.
               note: no key_ends test here, so a key that only starts with that part ("KEYBOARD" for
               "KEY.use") is taken as well */
            value = config_pos;
            fallback = 1;
        }
        while (*config_pos != '\0' && !LECSHARE_IS_SEPARATOR(*config_pos))
            config_pos++;
        /* note: *name_pos is '\0' also where name is only the start of the key ("KEY" against "KEYBOARD=..."):
           without the key_ends test, that item ends the search with what value holds */
        if (*name_pos == '\0' || fallback) {
            if (*config_pos != '\0') {
                /* cut the value out of the copy */
                *config_pos = '\0';
                config_pos++;
            } else {
                fallback = 0;
            }
            if (!fallback)
                return value;
            fallback = 0;
        }
        while (*config_pos != '\0' && LECSHARE_IS_SEPARATOR(*config_pos))
            config_pos++;
    }
    return value;
}

/* The length of the key part of a name: up to the first '.' or '=' (or the end), less the separators right before an '=', though never the first character (a key of separators alone has length 1). */
int __cdecl LecShare_GetKeyLength(char *name)
{
    char *start;
    char *end;

    end = start = name;
    while (*end != '\0' && *end != '.' && *end != '=')
        end++;
    if (end > start && *end == '=') {
        /* back over the separators before the '='.
           note: the walk stops at the first character without testing it, so a key of separators alone keeps one */
        do
            end--;
        while (end > start && *end != '\0' && LECSHARE_IS_SEPARATOR(*end));
        end++;
    }
    return end - start;
}

/* Default log hook in slot 8 of the service table: prints nothing and returns 0. */
int __cdecl LecShare_NullPrintf(char *format, ...)
{
    return 0;
}

/* Removes from a string in place every character outside 0x21-0x7f: spaces, control characters other than DEL, and bytes above 0x7f. */
void __cdecl LecShare_StripSpaces(char *str)
{
    char *dst;
    char *src;

    src = dst = str;
    while (*src != '\0') {
        if (!LECSHARE_IS_BLANK(*src))
            *dst++ = *src;
        src++;
    }
    /* note: the increment after the terminator is a dead store the code makes */
    *dst++ = '\0';
}

/* Case-insensitive string compare: the toupper difference at the first mismatch, 0 for equal strings, but -1 when both are empty. */
int __cdecl LecShare_StrCmpI(char *a, char *b)
{
    char *a_pos;
    char *b_pos;
    int diff;

    a_pos = a;
    b_pos = b;
    /* note: the loop does not run for two empty strings, which then compare unequal */
    diff = -1;
    while (*a_pos != '\0' || *b_pos != '\0') {
        diff = toupper(*a_pos++) - toupper(*b_pos++);
        if (diff != 0)
            break;
    }
    return diff;
}

/* Case-insensitive compare of at most count characters: as LecShare_StrCmpI, and -1 when count is 0. */
int __cdecl LecShare_StrNCmpI(char *a, char *b, int count)
{
    char *a_pos;
    char *b_pos;
    int diff;

    a_pos = a;
    b_pos = b;
    /* note: the loop does not run for a count of 0 or two empty strings, which then compare unequal */
    diff = -1;
    while (count-- && (*a_pos != '\0' || *b_pos != '\0')) {
        diff = toupper(*a_pos++) - toupper(*b_pos++);
        if (diff != 0)
            break;
    }
    return diff;
}
