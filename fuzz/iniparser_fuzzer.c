#include "iniparser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INI_FILE "example.ini"

static int error_callback(const char *format, ...)
{
    (void)format;
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size)
{
    FILE *ini;
    dictionary *dict;

    iniparser_set_error_callback(error_callback);

    if ((ini = fopen(INI_FILE, "w")) == NULL) {
        return -1;
    }

    fprintf(ini, "%.*s", (int)Size, Data);
    fclose(ini);
    dict = iniparser_load(INI_FILE);

    if (!dict) {
        return 0;
    }

    iniparser_freedict(dict);
    return 0;
}
