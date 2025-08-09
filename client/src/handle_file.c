/*
 * File Name: handle_file.c
 * Author Name: Arpit Patel
 * Created: 22 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/client.h"

char* get_filename(const char* message) {
        static char filename[256];
        memset(filename, 0, sizeof(filename));

        // Look for pattern like "/file command call from client [username] to send file [filename] to you."
        const char* start = strstr(message, "send file [");
        if (start) {
                start += strlen("send file [");
                const char* end = strchr(start, ']');
                if (end && end - start < sizeof(filename) - 1) {
                        strncpy(filename, start, end - start);
                        filename[end - start] = '\0';
                }
        }

        return filename;
}

FILE* open_unique_file(const char* base_name) {
        static char filename[350];  // Increased buffer size to prevent truncation
        strncpy(filename, base_name, sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';

        // Find the extension
        char name_part[256];
        char ext_part[50] = "";

        char *dot = strrchr(base_name, '.');
        if (dot) {
                size_t name_len = dot - base_name;
                if (name_len >= sizeof(name_part)) name_len = sizeof(name_part) - 1;
                strncpy(name_part, base_name, name_len);
                name_part[name_len] = '\0';
                strncpy(ext_part, dot, sizeof(ext_part) - 1);
                ext_part[sizeof(ext_part) - 1] = '\0';
        } else {
                strncpy(name_part, base_name, sizeof(name_part) - 1);
                name_part[sizeof(name_part) - 1] = '\0';
        }

        int count = 1;
        FILE* file_ptr = fopen(filename, "r");
        while (file_ptr != NULL) {
                fclose(file_ptr);
                // Check if the formatted string would exceed buffer size
                int needed = snprintf(NULL, 0, "%s(%d)%s", name_part, count, ext_part);
                if (needed >= sizeof(filename)) {
                        // Truncate name_part if necessary
                        size_t max_name_len = sizeof(filename) - strlen(ext_part) - 20; // 20 for "(count)" and safety
                        if (strlen(name_part) > max_name_len) {
                                name_part[max_name_len] = '\0';
                        }
                }
                snprintf(filename, sizeof(filename), "%s(%d)%s", name_part, count++, ext_part);
                file_ptr = fopen(filename, "r");
        }

        return fopen(filename, "w");
}
