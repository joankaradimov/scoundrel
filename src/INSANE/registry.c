#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* registry: INSANE's access to the Windows registry, a LecShare module. It keeps the path of one key under
   HKEY_LOCAL_MACHINE in four parts (software, company, product, version) and reads and writes values of that
   key. The front end sets the path to the game's own key as it starts and reads the values "CD Path" and
   "Source Dir" there; scripts can set another path and read and write values through their natives. Every
   value it writes gets the type REG_DWORD, strings too. */

/* The platform's names for the values the code passes (its headers define them so; no system header is included). */
#ifndef HKEY_LOCAL_MACHINE
#define HKEY_LOCAL_MACHINE ((HKEY)0x80000002)
#endif
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0L
#endif
#ifndef KEY_READ
#define KEY_READ 0x20019
#endif
#ifndef KEY_ALL_ACCESS
#define KEY_ALL_ACCESS 0xF003F
#endif
#ifndef REG_OPTION_NON_VOLATILE
#define REG_OPTION_NON_VOLATILE 0
#endif
#ifndef REG_DWORD
#define REG_DWORD 4
#endif

/* registry_config's options: the end of its list, and the name each other one sets. */
#ifndef REGISTRY_CONFIG_END
#define REGISTRY_CONFIG_END 0
#endif
#ifndef REGISTRY_CONFIG_PRODUCT
#define REGISTRY_CONFIG_PRODUCT 1
#endif
#ifndef REGISTRY_CONFIG_SOFTWARE
#define REGISTRY_CONFIG_SOFTWARE 2
#endif
#ifndef REGISTRY_CONFIG_COMPANY
#define REGISTRY_CONFIG_COMPANY 3
#endif
#ifndef REGISTRY_CONFIG_VERSION
#define REGISTRY_CONFIG_VERSION 4
#endif

/* Registers the module with LecShare: keeps its service table and configuration, registers both interfaces; 0. */
int __cdecl registry_register(LecShare_ServiceTable *lecshare, char *config)
{
    registry_lecshare = lecshare;
    registry_module_config = config;
    registry_lecshare->Register("LECMODULE=insane_registry", &registry_lecmodule_interface);
    registry_lecshare->Register("REGISTRY=insane", &registry_interface);
    return 0;
}

/* Sets the key path's names from a zero-terminated list of (option, string) pairs; -1 on an unknown option, else 0. */
int __cdecl registry_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    while (option != REGISTRY_CONFIG_END) {
        switch (option) {
        case REGISTRY_CONFIG_SOFTWARE:
            strcpy(registry_software, va_arg(args, char *));
            break;
        case REGISTRY_CONFIG_COMPANY:
            strcpy(registry_company, va_arg(args, char *));
            break;
        case REGISTRY_CONFIG_PRODUCT:
            strcpy(registry_product, va_arg(args, char *));
            break;
        case REGISTRY_CONFIG_VERSION:
            strcpy(registry_version, va_arg(args, char *));
            break;
        default:
            return -1;      /* note: returns without the va_end the normal path makes */
        }
        option = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* Unregisters both interfaces from LecShare, the REGISTRY one first. */
void __cdecl registry_unregister(void)
{
    registry_lecshare->Unregister("REGISTRY=insane");
    registry_lecshare->Unregister("LECMODULE=insane_registry");
}

/* LECMODULE slot 2: nothing to start; returns 0. */
int __cdecl registry_startup(void)
{
    return 0;
}

/* LECMODULE slot 3: nothing to shut down. */
void __cdecl registry_shutdown(void)
{
}

/* REGISTRY slot 0: sets the HKLM key path (software, company, product, version) the other slots use. */
void __cdecl registry_set_entry(char *software, char *company, char *product, char *version)
{
    strcpy(registry_software, software);
    strcpy(registry_company, company);
    strcpy(registry_product, product);
    strcpy(registry_version, version);
}

/* REGISTRY slot 4: creates the key path and writes size bytes; 0, or -1 on failure. */
int __cdecl registry_write_data(char *name, void *data, int size)
{
    HKEY software_key;
    HKEY company_key;
    HKEY product_key;
    HKEY version_key;
    DWORD disposition;
    LSTATUS status;

    if (name == NULL)
        return -1;
    software_key = company_key = product_key = version_key = NULL;
    status = RegCreateKeyExA(HKEY_LOCAL_MACHINE, registry_software, 0, "",
                             REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &software_key, &disposition);
    if (status == ERROR_SUCCESS)
        status = RegCreateKeyExA(software_key, registry_company, 0, "",
                                 REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &company_key, &disposition);
    if (status == ERROR_SUCCESS)
        status = RegCreateKeyExA(company_key, registry_product, 0, "",
                                 REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &product_key, &disposition);
    if (status == ERROR_SUCCESS)
        status = RegCreateKeyExA(product_key, registry_version, 0, "",
                                 REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &version_key, &disposition);
    if (status == ERROR_SUCCESS) {
        /* note: every value is written as REG_DWORD whatever its size, registry_write_string's strings too */
        status = RegSetValueExA(version_key, name, 0, REG_DWORD, data, size);
    }
    if (version_key != NULL)
        RegCloseKey(version_key);
    if (product_key != NULL)
        RegCloseKey(product_key);
    if (company_key != NULL)
        RegCloseKey(company_key);
    if (software_key != NULL)
        RegCloseKey(software_key);
    return status != ERROR_SUCCESS ? -1 : 0;
}

/* REGISTRY slots 3 and 5: reads a value of up to size bytes into data; 0, or -1 on failure. */
int __cdecl registry_read_data(char *name, void *data, int size)
{
    HKEY software_key;
    HKEY company_key;
    HKEY product_key;
    HKEY version_key;
    DWORD data_size = size;
    LSTATUS status;

    if (name == NULL || data == NULL)
        return -1;
    software_key = company_key = product_key = version_key = NULL;
    status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, registry_software, 0, KEY_READ, &software_key);
    if (status == ERROR_SUCCESS)
        status = RegOpenKeyExA(software_key, registry_company, 0, KEY_READ, &company_key);
    if (status == ERROR_SUCCESS)
        status = RegOpenKeyExA(company_key, registry_product, 0, KEY_READ, &product_key);
    if (status == ERROR_SUCCESS)
        status = RegOpenKeyExA(product_key, registry_version, 0, KEY_READ, &version_key);
    if (status == ERROR_SUCCESS)
        status = RegQueryValueExA(version_key, name, NULL, NULL, data, &data_size);
    if (version_key != NULL)
        RegCloseKey(version_key);
    if (product_key != NULL)
        RegCloseKey(product_key);
    if (company_key != NULL)
        RegCloseKey(company_key);
    if (software_key != NULL)
        RegCloseKey(software_key);
    return status != ERROR_SUCCESS ? -1 : 0;
}

/* REGISTRY slot 6: writes a string with its terminator. */
int __cdecl registry_write_string(char *name, char *str)
{
    return registry_write_data(name, str, strlen(str) + 1);
}

/* REGISTRY slot 2: writes a 4-byte value; 0, or -1 on failure. */
int __cdecl registry_write_value(char *name, int value)
{
    if (name == NULL)
        return -1;
    return registry_write_data(name, &value, sizeof(value));
}

/* REGISTRY slot 1: reads a 4-byte value; -1 when absent. */
int __cdecl registry_read_value(char *name)
{
    int value = -1;

    if (name != NULL)
        registry_read_data(name, &value, sizeof(value));
    return value;
}
