#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdint.h>
volatile LONG connected = 1;
DWORD WINAPI receive_message(LPVOID lpParam)
{
    SOCKET sock = (SOCKET)(uintptr_t)lpParam;
    char msg[1024];

    while (1)
    {
        int bytes = recv(sock, msg, sizeof(msg) - 1, 0);

        if (bytes <= 0)
        {
            InterlockedExchange(&connected, 0);
            printf("\nClient disconnected!\n");
            break;
        }

        msg[bytes] = '\0';
        printf("\nClient: %s", msg);
        printf("\nYou: ");
        fflush(stdout);
    }

    return 0;
}
int main()
{
    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server, client;
    int client_size;
    char msg[1024];
    WSAStartup(MAKEWORD(2, 2), &wsa);
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == INVALID_SOCKET)
    {
        printf("Socket creation failed!\n");
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR)
    {
        printf("Bind failed!\n");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    listen(server_socket, 1);
    printf("Server is running...\n");
    printf("Waiting for connection...\n");

    client_size = sizeof(client);

    client_socket = accept(server_socket, (struct sockaddr *)&client, &client_size);

    if (client_socket == INVALID_SOCKET)
    {
        printf("Connection failed!\n");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    printf("Client connected successfully!\n");
    HANDLE thread = CreateThread(
        NULL, 0, receive_message,
        (LPVOID)(uintptr_t)client_socket, 0, NULL
    );

    if (thread == NULL)
    {
        printf("Thread creation failed!\n");
        closesocket(client_socket);
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    while (InterlockedCompareExchange(&connected, 1, 1))
    {
        printf("You: ");
        fflush(stdout);

        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        if (strcmp(msg, "exit\n") == 0 || strcmp(msg, "exit") == 0)
            break;

        if (send(client_socket, msg, strlen(msg), 0) == SOCKET_ERROR)
        {
            printf("Message sending failed!\n");
            break;
        }
    }
    shutdown(client_socket, SD_BOTH);
    WaitForSingleObject(thread, INFINITE);

    CloseHandle(thread);
    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    printf("Chat ended!\n");
    return 0;
}
