#include <rva.h>

#include <Gfx/DisplayConfig.h>

DisplayConfig g_displayConfig = {0};

static char s_configValueNames[3][16] = {"GUID", "AutoSelect", "Version"};

i32 LoadDisplayConfig(DisplayConfig* config) {
    DWORD type = REG_BINARY;
    DWORD size = 2;
    HKEY key;
    b32 failed = true;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\ASCII\\GITEN_DDS", 0, KEY_QUERY_VALUE, &key)
        == ERROR_SUCCESS) {
        size = 1;
        if (RegQueryValueExA(key, s_configValueNames[2], NULL, &type, &config->version, &size)
                == ERROR_SUCCESS
            && config->version == 4) {
            size = sizeof(GUID);
            if (RegQueryValueExA(
                    key,
                    s_configValueNames[0],
                    NULL,
                    &type,
                    (BYTE*)&config->driver,
                    &size
                )
                == ERROR_SUCCESS) {
                size = 1;
                if (RegQueryValueExA(
                        key,
                        s_configValueNames[1],
                        NULL,
                        &type,
                        &config->autoSelect,
                        &size
                    )
                    == ERROR_SUCCESS) {
                    failed = false;
                }
            }
        }
    }
    if (failed) {
        SetDefaultDisplayConfig(config);
    }
    return RegCloseKey(key);
}

void SetDefaultDisplayConfig(DisplayConfig* config) {
    config->driver = GUID_NULL;
    config->autoSelect = 1;
    config->version = 4;
}
