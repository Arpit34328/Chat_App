/*
 * File Name: msg_handler.c
 * Author Name: Arpit Patel
 * Created: 13 June, 2025
 */

#include <stdio.h>
#include <stdint.h>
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

void handle_file_data_transfer(int sender_index) {
        char buffer[BUFFER_SIZE];
        int target_client_fd = -1;
        
        // Find the target client
        char *to_username = client_set[sender_index].msg_info->user_name;
        for (int client = 0; client < MAX_CLIENTS; client++) {
                if ((client_set[client].fd != -1) && (sender_index != client) &&
                    (strcmp(client_set[client].username, to_username) == 0)) {
                        target_client_fd = client_set[client].fd;
                        break;
                }
        }
        
        if (target_client_fd == -1) {
                const char *error_msg = "Target client disconnected during file transfer.";
                send(client_set[sender_index].fd, error_msg, strlen(error_msg), 0);
                return;
        }
        
        // Forward file data from sender to receiver
        uint32_t total_bytes = 0;
        while (1) {
                memset(buffer, 0, BUFFER_SIZE);
                int valread = read(client_set[sender_index].fd, buffer, BUFFER_SIZE - 1);
                
                if (valread > 0) {
                        buffer[valread] = '\0';
                        
                        // Check for end-of-file marker
                        if (strstr(buffer, "/endfile")) {
                                send(target_client_fd, buffer, valread, 0);
                                break;
                        }
                        
                        // Forward data to target client
                        send(target_client_fd, buffer, valread, 0);
                        total_bytes += valread;
                } else {
                        // Connection closed or error
                        break;
                }
        }
        
        printf("File transfer completed. Total bytes: %u\n", total_bytes);
        
        // Send success confirmation to sender
        const char *success_msg = "Your file sent to client successfully.";
        send(client_set[sender_index].fd, success_msg, strlen(success_msg), 0);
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
                // Notify the receiver about incoming file
                snprintf(buffer, BUFFER_SIZE, "/file command call from client [%s] to send file [%s] to you.", from_username, file_name);
                send(client_found, buffer, strlen(buffer), 0);

                // Send acknowledgment to sender to start file transfer
                memset(buffer, 0, BUFFER_SIZE);
                const char *ready_msg = "FILE_READY";
                strncpy(buffer, ready_msg, BUFFER_SIZE - 1);
                buffer[BUFFER_SIZE - 1] = '\0';
                send(client_set[index].fd, buffer, strlen(buffer), 0);

                printf("File transfer ready notification sent to sender.\n");
        }
        else {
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
