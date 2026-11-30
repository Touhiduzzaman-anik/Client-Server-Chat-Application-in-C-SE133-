#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdint.h>
volatile LONG connected = 1;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static int send_all(SOCKET sock, const char *message)
{
    size_t remaining = strlen(message);
    const char *cursor = message;

    while (remaining > 0)
    {
        int sent = send(sock, cursor, (int)remaining, 0);
        if (sent <= 0)
            return 0;

        cursor += sent;
        remaining -= (size_t)sent;
    }

    return 1;
}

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
            printf("\nServer disconnected!\n");
            break;
        }

        msg[bytes] = '\0';

        printf("\nServer: %s", msg);
        printf("You: ");
        fflush(stdout);
    }
    return 0;
}
int main()
{
    WSADATA wsa;
    SOCKET client_socket;
    struct sockaddr_in server;
    char ip[50];
    char msg[1024];

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        printf("Winsock failed!\n");
        return 1;
    }
    printf("Enter Server IP Address: ");
    if (fgets(ip, sizeof(ip), stdin) == NULL)
    {
        WSACleanup();
        return 1;
    }
    trim_newline(ip);

    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket == INVALID_SOCKET)
    {
        printf("Socket creation failed!\n");
        WSACleanup();
        return 1;
    }
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr(ip);
    if (server.sin_addr.s_addr == INADDR_NONE)
    {
        printf("Invalid IP address!\n");
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }
    if (connect(client_socket, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR)
    {
        printf("Connection failed!\n");
        printf("Check IP, Wi-Fi and Server status.\n");
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }
    printf("\nConnected to server successfully!\n");
    printf("Start chatting (type exit to quit)\n\n");
    HANDLE thread = CreateThread(
        NULL, 0, receive_message,
        (LPVOID)(uintptr_t)client_socket, 0, NULL
    );

    if (thread == NULL)
    {
        printf("Thread creation failed!\n");
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }
    while (InterlockedCompareExchange(&connected, 1, 1))
    {
        printf("You: ");
        fflush(stdout);

        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        trim_newline(msg);

        if (strcmp(msg, "exit") == 0)
            break;

        if (!send_all(client_socket, msg))
        {
            printf("Message sending failed!\n");
            break;
        }
    }
    shutdown(client_socket, SD_BOTH);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    closesocket(client_socket);
    WSACleanup();
    printf("\nChat ended!\n");
    return 0;
}