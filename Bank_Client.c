/******************************************************************************
 * File: Bank_Client.c
 * Author: Jacob Newberry
 * Date: 12/7/2026
 * Description: The client end of a banking application where a user can 
 * withdraw, deposit and check their balance. A log of all transactions is kept
 * in a csv file which is saved when the program is closed. A client connects
 * to the server using a TCP socket. The client sends requests and the server
 * processes them.
 * Note: The function client_init() is a modified version of the function
 * provided by TCP_Server2.c created by Bob Turney.
 * compile: using make
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 1234

int sock;

int client_init();

int main (void)
{
    int n;
    char line[MAX], ans[MAX];
    client_init();

    printf("Enter your account number: ");
    bzero(line, MAX);
    fgets(line, MAX, stdin);
    line[strlen(line)-1] = 0; //remove the \n
    n = write(sock, line, MAX); // send account number to server
    if (n < 0)
    {
        printf("write error \n");
    }
    while (strcmp(line,"exit")) // processing loop
    {
        printf("enter a command (withdraw <amount>, deposit <amount>, balance, exit): ");
        bzero(line, MAX);
        fgets(line, MAX, stdin);
        line[strlen(line)-1] = 0; //remove the \n
        //sends request to server
        n = write(sock, line, MAX);
        if (n < 0)
        {
        printf("write error \n");
        }
        //response from server
        n = read(sock, ans, MAX);
        if (n < 0)
        {
        printf("read error \n");
        }
        printf("%s\n", ans);
    }
    return 0;
}

//function to initialize the client socket
int client_init()
{
    int r;
    struct sockaddr_in server_addr;
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0)
    {
    printf("socket call failed\n");
    }

    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    server_addr.sin_port = htons(SERVER_PORT);

    r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0)
    {
    printf("connect failed\n");
    }

    printf("Welcome to banking application.\n");
    return 0;
}

