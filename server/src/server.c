/*
 * File Name: server.c
 * Author Name: Arpit Patel
 * Created: 08 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/poll.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <arpa/inet.h>

#include "include/server.h"

ClientInfo* client_set;
int client_counter = 0;

int start_server() {
        int server_fd, new_socket;
        struct sockaddr_in address;
        socklen_t addrlen = sizeof(address);
        char buffer[BUFFER_SIZE];

        struct pollfd fds[MAX_CLIENTS + 1];
        client_set = (ClientInfo*)calloc(MAX_CLIENTS, sizeof(ClientInfo));
        if (!client_set) {
                perror("Failed to allocate memory for client_set");
                exit(EXIT_FAILURE);
        }

        init_client();

        int opt = 1;
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd < 0) {
                perror("Socket failed");
                free(client_set);
                exit(EXIT_FAILURE);
        }

        if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
                perror("setsockopt");
                close(server_fd);
                free(client_set);
                exit(EXIT_FAILURE);
        }

        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(PORT);

        if (bind(server_fd, (struct sockaddr*)&address, sizeof(address))) {
                perror("Bind failed");
                close(server_fd);
                free(client_set);
                exit(EXIT_FAILURE);
        }

        if (listen(server_fd, MAX_CLIENTS)) {
                perror("Server can't listen");
                close(server_fd);
                free(client_set);
                exit(EXIT_FAILURE);
        }

        printf("Server listening on port %d...\n", PORT);
        printf("Maximum clients allowed: %d\n\n", MAX_CLIENTS);

        fds[0].fd = server_fd;
        fds[0].events = POLLIN;

        for (int i = 1; i <= MAX_CLIENTS; i++) {
                fds[i].fd = -1;
        }

        while (1) {
                memset(buffer, 0, BUFFER_SIZE);

                int activity = poll(fds, MAX_CLIENTS + 1, -1);
                if (activity < 0) {
                        perror("Poll error");
                        break;
                }

                // Handle new connections
                if (fds[0].revents & POLLIN) {
                        new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
                        if (new_socket >= 0) {
                                int valread = read(new_socket, buffer, BUFFER_SIZE - 1);
                                if (valread <= 0) {
                                        close(new_socket);
                                        continue;
                                }

                                buffer[valread] = '\0';

                                char username[USERNAME_SIZE] = {0};
                                extract_username(buffer, username);

                                int client_fd = -1;

                                for (int i = 1; i <= MAX_CLIENTS; i++) {
                                        if (fds[i].fd == -1) {
                                                fds[i].fd = new_socket;
                                                fds[i].events = POLLIN;
                                                client_fd = i;
                                                break;
                                        }
                                }

                                if (client_fd == -1) {
                                        snprintf(buffer, BUFFER_SIZE, "Server reaches its limit, Maximum %d clients are allowed to connect.", MAX_CLIENTS);
                                        send(new_socket, buffer, strlen(buffer), 0);
                                        close(new_socket);
                                }
                                else {
                                        printf("New connection accepted: username [%s]\n", username);
                                        printf("Client [%s]: %s\n", username, buffer);
                                        snprintf(buffer, BUFFER_SIZE, "Welcome %s, to my server.", username);
                                        send(new_socket, buffer, strlen(buffer), 0);

                                        add_client(client_fd - 1, username, new_socket, address);
                                }
                        }
                }

                // Handle client data
                for (int i = 1; i <= MAX_CLIENTS; i++) {
                        if (fds[i].fd != -1 && fds[i].revents & POLLIN) {
                                memset(buffer, 0, BUFFER_SIZE);
                                int valread = read(fds[i].fd, buffer, BUFFER_SIZE - 1);

                                if (valread > 0) {
                                        buffer[valread] = '\0';

                                        // Check if client is in file sending state
                                        if (client_set[i - 1].state == CLIENT_SENDING_FILE) {
                                                // Handle file data transfer
                                                handle_file_data_transfer(i - 1);
                                                client_set[i - 1].state = CLIENT_IDLE;
                                                continue;
                                        }

                                        input_parser(buffer, client_set[i - 1].msg_info);

                                        switch(client_set[i - 1].msg_info->command_type) {
                                                case BROADCAST:
                                                        broadcast(i - 1);
                                                        break;
                                                case MSG:
                                                        send_msg(i - 1);
                                                        break;
                                                case FILE_SEND:
                                                        transfer_file(i - 1);
                                                        client_set[i - 1].state = CLIENT_SENDING_FILE;
                                                        break;
                                                case LIST:
                                                        list_clients(i - 1);
                                                        break;
                                                case QUIT:
                                                        quit_client(i - 1);
                                                        close(fds[i].fd);
                                                        fds[i].fd = -1;
                                                        break;
                                                default:
                                                        {
                                                                char *default_msg = "Your message can't be interpreted properly.";
                                                                send(fds[i].fd, default_msg, strlen(default_msg), 0);
                                                        }
                                                        break;
                                        }
                                }
                                else if (valread == 0) {
                                        printf("Client [%s] disconnected unexpectedly.\n", client_set[i - 1].username);
                                        remove_client(i - 1);
                                        close(fds[i].fd);
                                        fds[i].fd = -1;
                                }
                        }
                }
        }

        close(server_fd);

        // Clean up allocated memory
        for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_set[i].msg_info) {
                        free(client_set[i].msg_info);
                }
        }
        free(client_set);

        return 0;
}
