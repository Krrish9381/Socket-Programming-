/*
 * UDP Calculator Client (Formatted Output Version)
 */

 #include<stdio.h>
 #include<stdlib.h>
 #include<string.h>
 #include<unistd.h>
 #include<arpa/inet.h>
 
 #define PORT 9001
 #define SERVER_IP "127.0.0.1"
 #define BUFFER_SIZE 1024
 
 int main() {
     int clientSocket;
     struct sockaddr_in serverAddr;
     socklen_t addrLen = sizeof(serverAddr);
 
     char buffer[BUFFER_SIZE];
 
     printf("=== UDP Calculator Client ===\n");
 
     // Create socket
     printf("Creating UDP socket...\n");
     clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
     if (clientSocket < 0) {
         perror("Socket creation failed");
         exit(EXIT_FAILURE);
     }
     printf("UDP Socket created successfully!\n");
 
     // Configure server
     memset(&serverAddr, 0, sizeof(serverAddr));
     serverAddr.sin_family = AF_INET;
     serverAddr.sin_port = htons(PORT);
     inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);
 
     printf("=============================================\n");
     printf("UDP CALCULATOR\n");
     printf("=============================================\n");
     printf("Enter expressions in format: num1 op num2\n");
     printf("Operators: + (add), - (subtract), * (multiply), / (divide)\n");
     printf("Type 'QUIT' to exit\n");
     printf("=============================================\n");
 
     while (1) {
         printf("Enter expression: ");
         fgets(buffer, BUFFER_SIZE, stdin);
 
         buffer[strcspn(buffer, "\n")] = '\0';
 
         sendto(clientSocket, buffer, strlen(buffer), 0,
                (struct sockaddr*)&serverAddr, addrLen);
 
         memset(buffer, 0, BUFFER_SIZE);
 
         recvfrom(clientSocket, buffer, BUFFER_SIZE, 0,
                  (struct sockaddr*)&serverAddr, &addrLen);
 
         printf("Server: %s\n", buffer);
 
         if (strcmp(buffer, "Server shutting down. Goodbye!") == 0) {
             break;
         }
     }
 
     close(clientSocket);
     printf("Calculator client closed.\n");
 
     return 0;
 }
 