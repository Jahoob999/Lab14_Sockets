/******************************************************************************
 * File: Bank_Server.c
 * Author: Jacob Newberry
 * Date: 12/7/2026
 * Description: The server end of a banking application where a user can 
 * withdraw, deposit and check their balance. A log of all transactions is kept
 * in a csv file which is saved when the program is closed. A client connects
 * to the server using a TCP socket. The client sends requests and the server
 * processes them.
 * Note: The function server_init() is a modified version of the function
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
#include <time.h>

#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 1234

int mysock;

int server_init();


int main (void)
{
    //structs used to determine date and time
    struct timespec ts;
    struct tm *local_time;

    socklen_t len;
    char line[MAX];
    char *token1, *token2;
    double balance = 1000; // initialize balance to 1000
    struct sockaddr_in client_addr;
    int account_num, csock, n;

    //log is kept in a csv file in the format
    //date_timestamp,account_number,action,amount,balance(after action)
    //if the action is balance, the amount will be 0
    FILE *fp = fopen("transaction_log.csv", "w");
    fprintf(fp, "Date/Time,Account,Action,Amount,Balance\n");

    server_init();

    while (1) //Try to accept a client request
    {
    printf("server: accepting new connection ...\n");
    len = sizeof(client_addr);
    csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
    if (csock < 0)
    {
        printf("server accept error \n");
    }
    printf("server accepted a client\n");
      
    n = recvfrom(csock, line, MAX, 0, NULL, NULL);
    if (n==0)
    {
      printf("server client died, server loops\n");
    }

    account_num = atoi(line); // get the account number from the client
    while(1)
    {
    n = recvfrom(csock, line, MAX, 0, NULL, NULL);
    if (n == 0)
    {
        printf("server client died, server loops\n");
        close(csock);
        break;
    }
    token1 = strtok(line, " ");
    token2 = strtok(NULL, " ");
    
    if(strcmp(token1, "withdraw") == 0)
    {
        //get time of transaction
        clock_gettime(CLOCK_REALTIME, &ts);
        local_time = localtime(&ts.tv_sec);

        double amount = atof(token2);
        if (amount <= balance)
        {
            //update the balance
            balance -= amount;

            //log the transaction to the csv file
            fprintf(fp, "%02d/%02d/%04d %02d:%02d:%02d,%d,Withdrawal,%.2f,%.2f\n", local_time->tm_mon, 
                local_time->tm_mday + 1, local_time->tm_year + 1900, local_time->tm_hour, local_time->tm_min, 
                local_time->tm_sec, account_num, amount, balance);
            fflush(fp); // flush the buffer to ensure the log is written to the file

            //update the new line to be sent to the client.
            sprintf(line, "Withdrew %.2f, new balance: %.2f\n", amount, balance);
        }
        else
        {
            strcpy(line, "Insufficient funds.");
        }
    }
    else if(strcmp(token1, "deposit") == 0)
    {
        //get time of transaction
        clock_gettime(CLOCK_REALTIME, &ts);
        local_time = localtime(&ts.tv_sec);
        double amount = atof(token2);
        //update the balance
        balance += amount;

        //log the transaction to the csv file
        fprintf(fp, "%02d/%02d/%04d %02d:%02d:%02d,%d,Deposit,%.2f,%.2f\n", local_time->tm_mon,
            local_time->tm_mday + 1, local_time->tm_year + 1900, local_time->tm_hour, local_time->tm_min,
            local_time->tm_sec, account_num, amount, balance);
        fflush(fp); // flush the buffer to ensure the log is written to the file

        //update the new line to be sent to the client.
        sprintf(line, "Deposited %.2f, new balance: %.2f\n", amount, balance);
    }
    else if(strcmp(token1, "balance") == 0)
    {
        //get time of transaction
        clock_gettime(CLOCK_REALTIME, &ts);
        local_time = localtime(&ts.tv_sec);
        //update the new line to be sent to the client.
        sprintf(line, "Current balance: %.2f\n", balance);

        //log the transaction to the csv file
        fprintf(fp, "%02d/%02d/%04d %02d:%02d:%02d,%d,Balance,0,%.2f\n", local_time->tm_mon, 
            local_time->tm_mday + 1, local_time->tm_year + 1900, local_time->tm_hour, 
            local_time->tm_min, local_time->tm_sec, account_num, balance);
        fflush(fp); // flush the buffer to ensure the log is written to the file
    }
    else if(strcmp(token1, "exit") == 0)
    {
        strcpy(line, "Thanks for banking with us!");
        //sends the exit message to the client so the client program can exit
        n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
        balance = 1000; // reset balance to 1000 for next client
        break;
    }
    else
    {
        strcpy(line, "Invalid command.");
    }

    //sends the response to the client
    n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    printf("Server: %s\n", line);
    }
    }

    fclose(fp);
    return 0;
}

//function to initialize the server socket
int server_init()
{
    int r;
    struct sockaddr_in server_addr;
    mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mysock < 0)
    {
    printf("socket call failed\n");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0)
    {
    printf("bind failed\n");
    }

    listen(mysock, 1); // queue length of 1 because only one client is expected at a time

    return 0;
}