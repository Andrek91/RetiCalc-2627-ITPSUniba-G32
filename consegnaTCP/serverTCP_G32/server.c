/*
 * server.c
 */
#if defined WIN32
#include <winsock.h>
#else
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define PROTOPORT 27015
#define QLEN 6
#define RESPONSE_SIZE 16


void ErrorHandler(char *errorMessage) {
    printf ("%s", errorMessage);
}

void ClearWinSock() {
    #if defined WIN32
    WSACleanup();
    #endif
}

int receiveInt(int socket, int *value) {
    uint32_t net;
    int totalBytesRcvd = 0;
    int bytesRcvd;

    while ( totalBytesRcvd < (int) sizeof(net)) {
        bytesRcvd = recv(socket, ((char *) &net) + totalBytesRcvd, (int) sizeof(net) - totalBytesRcvd, 0);
        if (bytesRcvd <= 0)
        {
            return -1;
        }
        totalBytesRcvd += bytesRcvd;
    }

    *value = (int) ntohl(net);
    return 0;
}


int main (int argc, char *argv[]) {

    int port;
    if (argc > 1)
    {
        port = atoi(argv[1]);
    } else {
        port = PROTOPORT;
    }

    if (port <= 0 || port > 65535)
    {
        printf("bad port number %s \n", argv[1]);
        return -1;
    }

    #if defined WIN32
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (iResult != 0)
    {
        ErrorHandler("Error at WSAStartup()\n");
        return 0;
    }
    #endif



    int MySocket;

    MySocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

    if(MySocket < 0) {
        ErrorHandler("socket creation failed.\n");
        ClearWinSock();
        return -1;
    }



    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = htonl(INADDR_ANY);
    sad.sin_port = htons( port );

    if (bind(MySocket, (struct sockaddr*) &sad, sizeof(sad)) <0)
    {
        ErrorHandler( "bind() failed.\n");
        closesocket(MySocket);
        ClearWinSock();
        return -1;
    }


    if (listen(MySocket, QLEN) < 0) {
        ErrorHandler("listen() failed.\n");
        closesocket(MySocket);
        ClearWinSock();
        return -1;
    }


    struct sockaddr_in cad;
    int clientSocket;
    int clientLen;
    printf("Waiting for a client to connect on port %d...\n", port);
    while (1) {

        clientLen = sizeof(cad);
        if ((clientSocket = accept(MySocket, (struct sockaddr *) &cad, &clientLen)) < 0)
        {
            ErrorHandler("accept() failed.\n");
            closesocket(MySocket);
            ClearWinSock();
            return 0;
        }
        printf("connesso con il client il cui nome IP: %s\n", inet_ntoa(cad.sin_addr));


        char* inputString = "connessione avvenuta";
        int stringLen = strlen(inputString);


        if (send(clientSocket, inputString, stringLen, 0) != stringLen)
        {
            ErrorHandler("send() sent a different number of bytes than expected\n");
            closesocket(clientSocket);
            continue;
        }

        int quit = 0;

        while (!quit)
        {
            int n1;
            if (receiveInt(clientSocket, &n1) < 0)
            {
                ErrorHandler("recv() failed or connection closed prematurely\n");
                quit = 1;
                continue;
            }

            int n2;
            if (receiveInt(clientSocket, &n2) < 0)
            {
                ErrorHandler("recv() failed or connection closed prematurely\n");
                quit = 1;
                continue;
            }

            int n3;
            if (receiveInt(clientSocket, &n3) < 0)
            {
                ErrorHandler("recv() failed or connection closed prematurely\n");
                quit = 1;
                continue;
            }

            int res = n1 + n2 - n3;
            printf("la somma di %d+%d-%d=%d\n", n1, n2, n3, res);

            char response[RESPONSE_SIZE];
            memset(response, 0, sizeof(response));
            if (res == 100)
            {
                strcpy(response, "QUIT");
                quit = 1;
            } else {
                sprintf(response, "%d", res);
            }

            if (send(clientSocket, response, RESPONSE_SIZE, 0) != RESPONSE_SIZE)
            {
                ErrorHandler("send() sent a different number of bytes than expected\n");
                quit = 1;
                continue;
            }
        }



        closesocket(clientSocket);



    }
}


