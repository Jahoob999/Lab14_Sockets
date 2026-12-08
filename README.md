# Lab14_Sockets
This repository contains a Server and a Client program for a banking application
## Bank_Server
This program is the server side of a banking application. When the program runs it waits for a client to connect to its TCP socket, when a client connects it sends its account number which is stored by the server and then the client sends an action. The Actions that can be processed by the server are: 
- withdraw `<amount>` 
- deposit `<amount>`
- balance, 
- exit

When the client requests a withdrawal or a deposit the server will remove/add that amount from their account, the withdrawal amount can not exceed the amount of money in the account. If the client requests balance the server responds with the current balance of the account. If the client requests exit then the connection with the client ends and the server waits for a new client to connect. All transactions processed are stored in transaction_log.csv in the format date_timestamp,account_number,action,amount,balance(after action)

## Bank_Client
This program is the server side of a banking application. To run the program first replace IP address on line 27 of Bank_Client.c with the ip address of the server. With the way the program is currently it will only work if the server and client are on the same device. Then make sure the server program is running and then run the Client program. If a connection is successfully established then the client will be prompted for their account number. After the client inputs an account number they are prompted to make an action, these actions are:
- withdraw `<amount>` 
- deposit `<amount>`
- balance, 
- exit

After the client types the desired action that request is sent to the server and processed by then server. The client will the recieve a message notifying them the action they just took and the new balance. If the client types exit the connection with the server is cut off and the program exits.