
/*
 * File Name: client.c
 * Author Name: Arpit Patel
 * Created: 09 June, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "include/client.h"

char buffer[BUFFER_SIZE];

int start_client() {
        int sock_fd = 0;
        struct sockaddr_in serv_addr;
        char server_ip[IP_SIZE] = {0};
        char username[USERNAME_SIZE] = {0};

        sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (sock_fd < 0) {
                perror("Socket creation error");
                return 1;
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(PORT);

        printf("Enter the IP address Where you want to connect: ");
        if (fgets(server_ip, IP_SIZE - 1, stdin) == NULL) {
                printf("Error reading server IP\n");
                close(sock_fd);
                return 1;
        }
        server_ip[strcspn(server_ip, "\n")] = '\0';

        if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
                printf("Invalid address / Address not supported\n");
                close(sock_fd);
                return 1;
        }

        if (connect(sock_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
                perror("Connection Failed");
                close(sock_fd);
                return 1;
        }

        printf("Connected to server at %s:%d\n", server_ip, PORT);

        memset(buffer, 0, BUFFER_SIZE);
        printf("Enter Your Name [GID_FirstName] (Don't use space, use '_'): ");
        if (fgets(username, USERNAME_SIZE - 1, stdin) == NULL) {
                printf("Error reading username\n");
                close(sock_fd);
                return 1;
        }
        username[strcspn(username, "\n")] = '\0';
        snprintf(buffer, BUFFER_SIZE, "Hello, I am %s.", username);
        send(sock_fd, buffer, strlen(buffer), 0);

        pthread_t recv_thread, send_thread;

        if (pthread_create(&recv_thread, NULL, handle_recv, &sock_fd) != 0) {
                perror("Failed to create the recv thread!");
                close(sock_fd);
                return 1;
        }

        usleep(100000);

        if (pthread_create(&send_thread, NULL, handle_send, &sock_fd) != 0) {
                perror("Failed to create the send thread!");
                pthread_cancel(recv_thread);
                close(sock_fd);
                return 1;
        }

        if (pthread_join(recv_thread, NULL) != 0) {
                perror("Can't complete the recv thread!");
        }

        if (pthread_join(send_thread, NULL) != 0) {
                perror("Can't complete the send thread!");
        }

        close(sock_fd);
        pthread_mutex_destroy(&print_mutex);
        return 0;
}
