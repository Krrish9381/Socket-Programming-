/*
 * TCP Echo Server - Formatted Output Version
 */

 #include<stdio.h>
 #include<stdlib.h>
 #include<string.h>
 #include<unistd.h>
 #include<ctype.h>
 #include<sys/types.h>
 #include<sys/socket.h>
 #include<netinet/in.h>
 #include<arpa/inet.h>
 
 #define PORT 9000
 #define BUFFER_SIZE 1024
 
 // Convert string to uppercase
 void toUpperCase(char *str) {
     for (int i = 0; str[i]; i++) {
         str[i] = toupper(str[i]);
     }
 }
 
 int main() {
     int serverSocket, clientSocket;
     struct sockaddr_in serverAddr, clientAddr;
     socklen_t addrLen = sizeof(clientAddr);
     char buffer[BUFFER_SIZE];
 
     printf("=== TCP Echo Server ===\n");
 
     // Create socket
     printf("Creating socket...\n");
     serverSocket = socket(AF_INET, SOCK_STREAM, 0);
     if (serverSocket < 0) {
         perror("Socket creation failed");
         exit(EXIT_FAILURE);
     }
     printf("Socket created successfully!\n");
 
     // Configure server
     serverAddr.sin_family = AF_INET;
     serverAddr.sin_addr.s_addr = INADDR_ANY;
     serverAddr.sin_port = htons(PORT);
 
     // Bind
     printf("Binding to port %d...\n", PORT);
     if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
         perror("Bind failed");
         close(serverSocket);
         exit(EXIT_FAILURE);
     }
     printf("Bind successful!\n");
 
     // Listen
     if (listen(serverSocket, 5) < 0) {
         perror("Listen failed");
         close(serverSocket);
         exit(EXIT_FAILURE);
     }
     printf("Server listening on port %d...\n", PORT);
     printf("Waiting for client connection...\n");
 
     // Accept one client
     clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addrLen);
     if (clientSocket < 0) {
         perror("Accept failed");
         close(serverSocket);
         exit(EXIT_FAILURE);
     }
 
     printf("Client connected from %s:%d\n",
            inet_ntoa(clientAddr.sin_addr),
            ntohs(clientAddr.sin_port));
 
     // Communication loop
     while (1) {
         memset(buffer, 0, BUFFER_SIZE);
 
         int bytes = recv(clientSocket, buffer, BUFFER_SIZE, 0);
         if (bytes <= 0) break;
 
         buffer[strcspn(buffer, "\n")] = '\0';
 
         printf("Received: %s\n", buffer);
 
         // Convert to uppercase
         toUpperCase(buffer);
 
         // EXIT handling
         if (strcmp(buffer, "EXIT") == 0) {
             char *msg = "Goodbye! Connection closing.";
             send(clientSocket, msg, strlen(msg), 0);
             printf("Client requested exit. Closing connection.\n");
             break;
         }
 
         // Send uppercase response
         send(clientSocket, buffer, strlen(buffer), 0);
         printf("Sent: %s\n", buffer);
     }
 
     close(clientSocket);
     close(serverSocket);
 
     printf("Server shutdown complete.\n");
 
     return 0;
 }
 