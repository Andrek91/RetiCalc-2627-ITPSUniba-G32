/*
 * client.c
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
#define BUFFERSIZE 512
#define IP_HOST 20
#define RESPONSE_SIZE 16

void ErrorHandler(char *errorMessage) {
    printf("%s", errorMessage);
}

void ClearWinSock() {
    #if defined WIN32
    WSACleanup();
    #endif
}

int readInt(char *prompt, int *value) {
    int result;
    int c;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%d", value);

        while ((c = getchar()) != '\n' && c != EOF) {}

        if (result == 1)
        {
            return 0;
        } else if(result == EOF) {
            return -1;
        } else {
            printf("Valore non valido, riprova\n");
        }
    }
}

int main (void) {

    #if defined WIN32
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (iResult != 0)
    {
    	ErrorHandler("error at WSASturtup\n");
        return -1;
    }
    #endif


    int Csocket;
    Csocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

    if(Csocket < 0) {
        ErrorHandler("socket creation failed.\n");
        closesocket(Csocket);
        ClearWinSock();
        return -1;
    }


    char ip[IP_HOST];
    printf("Inserisci IP host: ");
    if (scanf("%19s", ip) != 1)
    {
        closesocket(Csocket);
        ClearWinSock();
        return -1;
    }

    int port;
    if (readInt("Inserisci numero porta host: ", &port) < 0)
    {
        closesocket(Csocket);
        ClearWinSock();
        return -1;
    }



    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = inet_addr(ip);
    sad.sin_port = htons(port);

    if (connect(Csocket, (struct sockaddr*) &sad, sizeof(sad)) < 0)
    {
        ErrorHandler( "Failed to connect.\n");
        closesocket(Csocket);
        ClearWinSock();
        return -1;
    }



    int bytesRcvd;
    int totalBytesRcvd = 0;
    char buf[BUFFERSIZE];
    printf("Received: ");


    if ((bytesRcvd = recv(Csocket, buf, BUFFERSIZE -1, 0)) <= 0)
    {
        ErrorHandler("recv() failed or connection closed prematurely\n");
        closesocket(Csocket);
        ClearWinSock();
        return -1;
    }
    buf[bytesRcvd] = '\0';
    printf("%s\n", buf);


    while(1) {

        int n1;
        if (readInt("Inserisci il primo numero: ", &n1) < 0)
        {
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }


        int n2;
        if (readInt("Inserisci il secondo numero: ", &n2) < 0)
        {
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }

        int n3;
        if (readInt("Inserisci il terzo numero: ", &n3) < 0)
        {
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }

        uint32_t n1Net = htonl((uint32_t) n1);
        if (send(Csocket, (char *) &n1Net, sizeof(n1Net), 0) != (int) sizeof(n1Net))
        {
            ErrorHandler("send() sent a different number of bytes than expected\n");
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }

        uint32_t n2Net = htonl((uint32_t) n2);
        if (send(Csocket, (char *) &n2Net, sizeof(n2Net), 0) != (int) sizeof(n2Net))
        {
            ErrorHandler("send() sent a different number of bytes than expected\n");
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }

        uint32_t n3Net = htonl((uint32_t) n3);
        if (send(Csocket, (char *) &n3Net, sizeof(n3Net), 0) != (int) sizeof(n3Net))
        {
            ErrorHandler("send() sent a different number of bytes than expected\n");
            closesocket(Csocket);
            ClearWinSock();
            return -1;
        }

        totalBytesRcvd = 0;
        char response[RESPONSE_SIZE];

        while (totalBytesRcvd < RESPONSE_SIZE)
        {
            bytesRcvd = recv(Csocket, response + totalBytesRcvd, RESPONSE_SIZE - totalBytesRcvd, 0);
            if (bytesRcvd <= 0)
            {
                ErrorHandler("recv() failed or connection closed prematurely\n");
                closesocket(Csocket);
                ClearWinSock();
                return -1;
            }
            totalBytesRcvd += bytesRcvd;

        }
        response[RESPONSE_SIZE - 1]= '\0';

        printf("Risposta: %s\n", response);

        if (strcmp(response, "QUIT") == 0)
        {
            break;
        }

    }



    closesocket(Csocket);
    ClearWinSock();
    printf("\n");
    return 0;
}


