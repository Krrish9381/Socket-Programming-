/*
 * TCP Echo Client - Formatted Output Version
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main()
{
    int clientSocket;
    struct sockaddr_in serverAddr;
    char buffer[BUFFER_SIZE];

    printf("=== TCP Echo Client ===\n");

    // Create socket
    printf("Creating socket...\n");
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully!\n");

    // Configure server
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    // Connect
    printf("Connecting to server at %s:%d...\n", SERVER_IP, PORT);
    if (connect(clientSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Connection failed");
        close(clientSocket);
        exit(EXIT_FAILURE);
    }
    printf("Connected to server!\n");

    printf("Type messages to send (type 'EXIT' to quit):\n");
    printf("============================================\n");

    while (1)
    {
        printf("You: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        send(clientSocket, buffer, strlen(buffer), 0);

        memset(buffer, 0, BUFFER_SIZE);
        recv(clientSocket, buffer, BUFFER_SIZE, 0);

        printf("Server: %s\n", buffer);

        if (strcmp(buffer, "Goodbye! Connection closing.") == 0)
        {
            break;
        }
    }

    close(clientSocket);
    printf("Connection closed.\n");

    return 0;
}
