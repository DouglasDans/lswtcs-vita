/*
 * Copyright (C) 2021      Andy Nguyen
 * Copyright (C) 2022-2023 Volodymyr Atamanenko
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#include <stdio.h>
#include <string.h>
#include "settings.h"

#define CONFIG_FILE_PATH DATA_PATH"config.txt"

bool setting_openWebBrowser;
bool setting_patchControls;

void settings_reset() {
    setting_openWebBrowser = false;
    setting_patchControls = true;
}

static void read_setting(const char *line) {
    char key[30], value, extra;
    if (sscanf(line, " %29s %c %c", key, &value, &extra) != 2) return;
    if (value != '0' && value != '1') return;
    if (!strcmp(key, "setting_openWebBrowser")) setting_openWebBrowser = value == '1';
    if (!strcmp(key, "setting_patchControls")) setting_patchControls = value == '1';
}

void settings_load(void) {
    settings_reset();
    FILE *config = fopen(CONFIG_FILE_PATH, "r");
    if (!config) return;
    char line[128];
    while (fgets(line, sizeof line, config)) {
        if (!strchr(line, '\n') && !feof(config)) {
            int c;
            do { c = fgetc(config); } while (c != EOF && c != '\n');
            continue;
        }
        read_setting(line);
    }
    fclose(config);
}

void settings_save() {
    FILE *config = fopen(CONFIG_FILE_PATH, "w+");

    if (config) {
        fprintf(config, "%s %d\n", "setting_openWebBrowser", setting_openWebBrowser ? 1 : 0);
        fprintf(config, "%s %d\n", "setting_patchControls", setting_patchControls ? 1 : 0);
        fclose(config);
    }
}
