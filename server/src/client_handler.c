/*
 * File Name: client_handler.c
 * Author Name: Arpit Patel
 * Created: 10 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>

#include "include/server.h"

void extract_username(const char* msg, char* username) {
        const char* prefix = "Hello, I am ";
        char* start = strstr(msg, prefix);

        if (start) {
                start += strlen(prefix);
                char* end = strchr(start, '.');

                if (end) {
                        int len = end - start;
                        if (len > USERNAME_SIZE - 1) len = USERNAME_SIZE - 1;
                        strncpy(username, start, len);
                        username[len] = '\0';

                        char* newline = strchr(username, '\n');
                        if (newline) *newline = '\0';
                }
        }
}

void init_msgInfo(MsgInfo *msg) {
        if (msg) {
                msg->command_type = 0;
                memset(msg->user_name, 0, USERNAME_SIZE);
                memset(msg->file_name, 0, FILENAME_SIZE);
                memset(msg->data, 0, DATA_SIZE);
        }
}

void init_client() {
        for (int index = 0; index < MAX_CLIENTS; index++) {
                client_set[index].fd = -1;
                client_set[index].ip = 0;
                client_set[index].port = 0;
                client_set[index].state = CLIENT_IDLE;
                memset(client_set[index].username, 0, USERNAME_SIZE);

                client_set[index].msg_info = malloc(sizeof(MsgInfo));
                if (client_set[index].msg_info) {
                        init_msgInfo(client_set[index].msg_info);
                }
        }
}

int add_client(int index, const char* username, int client_fd, struct sockaddr_in client_addr) {
        if (index >= 0 && index < MAX_CLIENTS && client_counter < MAX_CLIENTS && client_set[index].fd == -1) {
                client_set[index].fd = client_fd;
                client_set[index].ip = client_addr.sin_addr.s_addr;
                client_set[index].port = client_addr.sin_port;
                client_set[index].state = CLIENT_IDLE;
                strncpy(client_set[index].username, username, USERNAME_SIZE - 1);
                client_set[index].username[USERNAME_SIZE - 1] = '\0';
                client_counter++;
                printf("************* Total clients: %d *************\n\n", client_counter);
                return 1;
        }
        return 0;
}

int remove_client(int index) {

        if (index >= 0 && index < MAX_CLIENTS && client_counter > 0 && client_set[index].fd != -1) {
                printf("Client [%s] disconnected. \n\n", client_set[index].username);
                if (client_set[index].msg_info) {
                        init_msgInfo(client_set[index].msg_info);
                }

                client_set[index].fd = -1;
                client_set[index].ip = -1;
                client_set[index].port = -1;
                client_set[index].state = CLIENT_IDLE;
                memset(client_set[index].username, 0, USERNAME_SIZE);
                client_counter--;
                printf("************* Total clients: %d *************\n\n", client_counter);
                return 1;
        }

        return 0;

}

int get_current_clients(char* client_list, int current_client) {

        int found = 0;
        char* temp = client_list;

        for (int index = 0; index < MAX_CLIENTS; index++) {
                if ((client_set[index].fd != -1) && (strcmp(client_set[index].username, client_set[current_client].username) != 0)) {
                        int username_len = strlen(client_set[index].username);
                        strncpy(temp, client_set[index].username, username_len);
                        temp += username_len;
                        *temp = '\n';
                        temp++;
                        found = 1;
                }
        }

        if (found) {
                temp --;
                *temp = '\0';
                /*
                int len = strlen(client_list);
                temp = client_list;
                temp += len - 1;
                *temp = '\0';
                */
        }

        return found;

}

void input_parser(const char *input, MsgInfo *msg_info) {

        char buffer[DATA_SIZE];
        strncpy(buffer, input, DATA_SIZE - 1);
        buffer[DATA_SIZE - 1] = '\0';

        init_msgInfo(msg_info);

        if (buffer[0] != '/') {

                msg_info->command_type = BROADCAST;
                strncpy(msg_info->data, buffer, strlen(buffer));
                msg_info->data[DATA_SIZE - 1] = '\0';
                msg_info->data[strcspn(msg_info->data, "\n")] = '\0';

        }

        else {

                char *command = strtok(buffer, " ");
                if (strncmp(command, "/msg", 4) == 0) {
                        msg_info->command_type = MSG;
                        char *user = strtok(NULL, " ");
                        char *text = strtok(NULL, "");

                        if (user) {
                                strncpy(msg_info->user_name, user, USERNAME_SIZE - 1);
                                msg_info->user_name[USERNAME_SIZE - 1] = '\0';
                        }
                        if (text) {
                                strncpy(msg_info->data, text, DATA_SIZE - 1);
                                msg_info->data[DATA_SIZE - 1] = '\0';
                                msg_info->data[strcspn(msg_info->data, "\n")] = '\0';
                        }
                }
                else if (strncmp(command, "/file", 5) == 0) {
                        msg_info->command_type = FILE_SEND;
                        char *user = strtok(NULL, " ");
                        char *filename = strtok(NULL, "");

                        if (user) {
                                strncpy(msg_info->user_name, user, USERNAME_SIZE - 1);
                                msg_info->user_name[USERNAME_SIZE - 1] = '\0';
                        }
                        if (filename) {
                                strncpy(msg_info->file_name, filename, FILENAME_SIZE - 1);
                                msg_info->file_name[FILENAME_SIZE - 1] = '\0';
                                msg_info->file_name[strcspn(msg_info->file_name, "\n")] = '\0';
                        }
                }
                else if (strncmp(command, "/list", 5) == 0) {
                        msg_info->command_type = LIST;
                }
                else if (strncmp(command, "/quit", 5) == 0) {
                        msg_info->command_type = QUIT;
                }
                else {
                        msg_info->command_type = 0;
                }
        }
}
