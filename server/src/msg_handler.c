
/*
 * File Name: msg_handler.c
 * Author Name: Arpit Patel
 * Created: 13 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "include/server.h"

void broadcast(int index) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int found_clients = 0;
        char *msg = client_set[index].msg_info->data;
        char *from_username = client_set[index].username;

        printf("/broadcast msg called from [%s], send msg [%s] to all.\n\n", from_username, msg);

        for (int client = 0; client < MAX_CLIENTS; client++) {
                if ((client_set[client].fd != -1) && (index != client)) {
                        snprintf(buffer, BUFFER_SIZE, "client [%s]: %s", from_username, msg);
                        send(client_set[client].fd, buffer, strlen(buffer), 0);
                        found_clients = 1;
                }
        }

        const char *response = found_clients ? 
                "Your message sent to all clients successfully." : 
                "Sorry No Clients found! other than you.";

        strncpy(buffer, response, BUFFER_SIZE - 1);
        buffer[BUFFER_SIZE - 1] = '\0';
        send(client_set[index].fd, buffer, strlen(buffer), 0);
}

void send_msg(int index) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int found_client = 0;
        char *msg = client_set[index].msg_info->data;
        char *from_username = client_set[index].username;
        char *to_username = client_set[index].msg_info->user_name;

        printf("/msg command called from [%s], send msg [%s] to [%s].\n\n", from_username, msg, to_username);

        for (int client = 0; client < MAX_CLIENTS; client++) {
                if ((client_set[client].fd != -1) && (index != client) && 
                    (strcmp(client_set[client].username, to_username) == 0)) {
                        
                        snprintf(buffer, BUFFER_SIZE, "client [%s]: %s", from_username, msg);
                        send(client_set[client].fd, buffer, strlen(buffer), 0);
                        found_client = 1;
                        break;
                }
        }

        const char *response = found_client ?
                "Your message sent to client successfully." :
                "Sorry No Client found! with this name.";

        strncpy(buffer, response, BUFFER_SIZE - 1);
        buffer[BUFFER_SIZE - 1] = '\0';
        send(client_set[index].fd, buffer, strlen(buffer), 0);
}

void transfer_file(int index) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int client_found = -1;
        char *file_name = client_set[index].msg_info->file_name;
        char *from_username = client_set[index].username;
        char *to_username = client_set[index].msg_info->user_name;

        printf("/file command called from [%s], send file [%s] to [%s].\n\n", from_username, file_name, to_username);

        for (int client = 0; client < MAX_CLIENTS; client++) {
                if ((client_set[client].fd != -1) && (index != client) && 
                    (strcmp(client_set[client].username, to_username) == 0)) {
                        client_found = client_set[client].fd;
                        break;
                }
        }

        if (client_found != -1) {
                FILE *file_ptr = fopen(file_name, "r");
                if (!file_ptr) {
                        perror("Error opening file!");
                        const char *file_not_found = "File Not found!";
                        strncpy(buffer, file_not_found, BUFFER_SIZE - 1);
                        buffer[BUFFER_SIZE - 1] = '\0';
                        send(client_set[index].fd, buffer, strlen(buffer), 0);
                        return;
                }

                snprintf(buffer, BUFFER_SIZE, "/file command call from client [%s] to send file [%s] to you.", from_username, file_name);
                send(client_found, buffer, strlen(buffer), 0);

                memset(buffer, 0, BUFFER_SIZE);
                while (fgets(buffer, BUFFER_SIZE - 1, file_ptr)) {
                        send(client_found, buffer, strlen(buffer), 0);
                }

                const char *end_of_file = "/endfile File sent successfully";
                strncpy(buffer, end_of_file, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
                send(client_found, buffer, strlen(buffer), 0);

                fclose(file_ptr);
                
                const char *success_msg = "Your file sent to client successfully.";
                strncpy(buffer, success_msg, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
                send(client_set[index].fd, buffer, strlen(buffer), 0);
        } else {
                const char *not_found_msg = "Sorry! No client found with this name.";
                strncpy(buffer, not_found_msg, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
                send(client_set[index].fd, buffer, strlen(buffer), 0);
        }
}

void list_clients(int index) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        printf("/list command called from [%s].\n\n", client_set[index].username);
        
        char* client_list = calloc(MAX_CLIENTS * USERNAME_SIZE + 50, sizeof(char));
        if (!client_list) {
                const char *error_msg = "Memory allocation error.";
                strncpy(buffer, error_msg, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
                send(client_set[index].fd, buffer, strlen(buffer), 0);
                return;
        }
        
        int client_found = get_current_clients(client_list, index);

        if (client_found) {
                snprintf(buffer, BUFFER_SIZE, "List of All Clients:\n%s", client_list);
        } else {
                const char *client_not_found = "Currently No Other Client Available.";
                strncpy(buffer, client_not_found, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
        }

        send(client_set[index].fd, buffer, strlen(buffer), 0);
        free(client_list);
}

void quit_client(int index) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        printf("/quit command called from [%s].\n\n", client_set[index].username);

        snprintf(buffer, BUFFER_SIZE, "Good Bye, %s.", client_set[index].username);
        send(client_set[index].fd, buffer, strlen(buffer), 0);
        remove_client(index);
}
