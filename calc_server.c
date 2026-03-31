/*
 * UDP Calculator Server (Formatted Output Version)
 */

 #include<stdio.h>
 #include<stdlib.h>
 #include<string.h>
 #include<unistd.h>
 #include<arpa/inet.h>
 
 #define PORT 9001
 #define BUFFER_SIZE 1024
 
 int main() {
     int serverSocket;
     struct sockaddr_in serverAddr, clientAddr;
     socklen_t addrLen = sizeof(clientAddr);
 
     char buffer[BUFFER_SIZE];
     char result[BUFFER_SIZE];
 
     printf("=== UDP Calculator Server ===\n");
 
     // Create socket
     printf("Creating UDP socket...\n");
     serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
     if (serverSocket < 0) {
         perror("Socket creation failed");
         exit(EXIT_FAILURE);
     }
     printf("UDP Socket created successfully!\n");
 
     // Configure server
     memset(&serverAddr, 0, sizeof(serverAddr));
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
 
     printf("Calculator server running on port %d...\n", PORT);
     printf("Waiting for calculations...\n");
     printf("================================\n");
 
     while (1) {
         memset(buffer, 0, BUFFER_SIZE);
 
         int bytes = recvfrom(serverSocket, buffer, BUFFER_SIZE, 0,
                              (struct sockaddr*)&clientAddr, &addrLen);
 
         if (bytes < 0) {
             perror("recvfrom failed");
             continue;
         }
 
         buffer[strcspn(buffer, "\n")] = '\0';
 
         printf("Received from %s:%d - Expression: %s\n",
                inet_ntoa(clientAddr.sin_addr),
                ntohs(clientAddr.sin_port),
                buffer);
 
         // check QUIT
         if (strcmp(buffer, "QUIT") == 0) {
             char *msg = "Server shutting down. Goodbye!";
             sendto(serverSocket, msg, strlen(msg), 0,
                    (struct sockaddr*)&clientAddr, addrLen);
 
             printf("Quit command received. Shutting down.\n");
             break;
         }
 
         int a, b;
         char op;
 
         if (sscanf(buffer, "%d %c %d", &a, &op, &b) != 3) {
             strcpy(result, "Error: Invalid expression!");
         } else {
             int res;
             int valid = 1;
 
             switch(op) {
                 case '+': res = a + b; break;
                 case '-': res = a - b; break;
                 case '*': res = a * b; break;
                 case '/':
                     if (b == 0) {
                         valid = 0;
                         strcpy(result, "Error: Division by zero!");
                     } else {
                         res = a / b;
                     }
                     break;
                 default:
                     valid = 0;
                     strcpy(result, "Error: Invalid operator!");
             }
 
             if (valid) {
                 sprintf(result, "Result = %d", res);
             }
         }
 
         sendto(serverSocket, result, strlen(result), 0,
                (struct sockaddr*)&clientAddr, addrLen);
 
         printf("Response sent: %s\n", result);
     }
 
     close(serverSocket);
     printf("Server shutdown complete.\n");
 
     return 0;
 }
 