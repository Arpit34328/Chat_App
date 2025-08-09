/*
 * File Name: sender_receiver.c
 * Author Name: Arpit Patel
 * Created: 22 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>  // Added for send() function

#include "include/client.h"

extern char buffer[BUFFER_SIZE];
pthread_mutex_t print_mutex = PTHREAD_MUTEX_INITIALIZER;
int should_exit = 0;

void* handle_recv(void *arg) {
        int sock_fd = *((int*)arg);
        char local_buffer[BUFFER_SIZE];

        while (!should_exit) {
                memset(local_buffer, 0, BUFFER_SIZE);
                int valread = read(sock_fd, local_buffer, BUFFER_SIZE - 1);

                if (valread > 0) {
                        local_buffer[valread] = '\0';

                        char *get_file = strstr(local_buffer, GET_FILE);
                        char *goodBye = strstr(local_buffer, GOODBYE);

                        if (get_file) {
                                char *file_name = get_filename(local_buffer);

                                pthread_mutex_lock(&print_mutex);
                                printf("\nServer: %s\n", local_buffer);

                                if (strlen(file_name) > 0) {
                                        FILE *file_ptr = open_unique_file(file_name);
                                        if (file_ptr) {
                                                printf("Receiving file: %s\n", file_name);

                                                while (1) {
                                                        memset(local_buffer, 0, BUFFER_SIZE);
                                                        valread = read(sock_fd, local_buffer, BUFFER_SIZE - 1);

                                                        if (valread > 0) {
                                                                local_buffer[valread] = '\0';

                                                                char *end_of_file = strstr(local_buffer, END_FILE);
                                                                if (end_of_file) {
                                                                        printf("File received successfully!\n");
                                                                        break;
                                                                }

                                                                fprintf(file_ptr, "%s", local_buffer);
                                                        } else {
                                                                break;
                                                        }
                                                }
                                                fclose(file_ptr);
                                        } else {
                                                printf("Error: Could not create file for writing\n");
                                        }
                                }

                                printf("\nEnter message (type '/quit'): ");
                                fflush(stdout);
                                pthread_mutex_unlock(&print_mutex);
                        }
                        else if (goodBye) {
                                pthread_mutex_lock(&print_mutex);
                                printf("\n%s\n", local_buffer);
                                pthread_mutex_unlock(&print_mutex);
                                should_exit = 1;
                                break;
                        }
                        else {
                                pthread_mutex_lock(&print_mutex);
                                printf("\nServer: %s\n", local_buffer);
                                printf("\nEnter message (type '/quit'): ");
                                fflush(stdout);
                                pthread_mutex_unlock(&print_mutex);
                        }

                        // Check for server limit message
                        if (strstr(local_buffer, "Server reaches its limit")) {
                                should_exit = 1;
                                break;
                        }
                } else if (valread == 0) {
                        printf("\nServer disconnected\n");
                        should_exit = 1;
                        break;
                } else {
                        perror("Read error");
                        should_exit = 1;
                        break;
                }
        }
        return NULL;
}

void* handle_send(void *arg) {
        int sock_fd = *((int*)arg);
        char send_buffer[BUFFER_SIZE];

        while (!should_exit) {
                memset(send_buffer, 0, BUFFER_SIZE);

                if (fgets(send_buffer, BUFFER_SIZE, stdin) == NULL) {
                        should_exit = 1;
                        break;
                }

                if (send(sock_fd, send_buffer, strlen(send_buffer), 0) < 0) {
                        perror("Send failed");
                        should_exit = 1;
                        break;
                }

                if (strncmp(send_buffer, "/quit", 5) == 0) {
                        should_exit = 1;
                        break;
                }
        }

        return NULL;
}
