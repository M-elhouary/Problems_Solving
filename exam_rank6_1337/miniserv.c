#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>



int sockfd = 0; // socket file descriptor
int  nfds = 0; // number of file descriptors
int  id = 0; // client id

int  ids[1024]; // client ids

int  idx[1024]; // client indices




char buf[600020]; // buffer for sending messages
char msg[600000]; // buffer for receiving messages
char clients[1024][600000]; // buffers for each client

fd_set fds; // file descriptor set
fd_set rfds; // read file descriptor set

void err(char *s)
{
    write(2, s, strlen(s));
    exit(1);
}

// send_all sends the message in buf to all clients except the author and the server socket 
void send_all(int author)
{
    for (int i = 0; i < nfds; i++)
    {
        if (i != sockfd && i != author && FD_ISSET(i, &fds))
            send(i, buf, strlen(buf), 0);
    }
}
int main(int ac, char **av)
{
    if (ac != 2)
        err("Wrong number of arguments\n");

    struct sockaddr_in addr;
    bzero(&addr, sizeof(addr)); // initialize the address structure to zero
    addr.sin_family = AF_INET; // set the address family to AF_INET (IPv4)
    addr.sin_addr.s_addr = htonl(2130706433); // 127.0.0.1 inet_addr("127.0.0.1")
    addr.sin_port = htons(atoi(av[1])); // check truc in  the exam session 

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ||
        bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0 ||
        listen(sockfd, 10) < 0)
            err("Fatal error\n");


    FD_ZERO(&fds); // initialize the file descriptor set

    FD_SET(sockfd, &fds); // add the server socket to the file descriptor set

    nfds = sockfd + 1; // set the number of file descriptors to the server socket + 1

    while (1)
    {
        rfds = fds; // copy the file descriptor set to the read file descriptor set

        // wait for an event on one of the file descriptors in the read file descriptor set
        if (select(nfds, &rfds, NULL, NULL, NULL) < 0)
            err("Fatal error\n");

        // loop through all file descriptors to check which one has an event
        for (int fd = 0; fd < nfds; fd++)
        {
            // check if the file descriptor has an event
            if (!FD_ISSET(fd, &rfds))
                continue;
            // if the event is on the server socket, accept the new client connection
            if (fd == sockfd)
            {
                // accept the new client connection and get the client socket file descriptor
                int cli = accept(sockfd, NULL, NULL);
                // if the client socket file descriptor is valid, add it to the file descriptor set and update the number of file descriptors
                if (cli >= 0)
                {
                    FD_SET(cli, &fds); // add the client socket to the file descriptor set
                    if (cli >= nfds)
                        nfds = cli + 1; // update the number of file descriptors if the client socket is greater than the current number of file descriptors
                    ids[cli] = id++; // assign a unique id to the client
                    idx[cli] = 0; // initialize the client index to 0
                    sprintf(buf, "server: client %d just arrived\n", ids[cli]); // create a message indicating that the client has arrived
                    send_all(cli); // send the message to all clients except the new client and the server socket
                }
            }
            else
            {
                // if the event is on a client socket, receive the message from the client
                int r = recv(fd, msg, sizeof(msg) - 1, 0);
                // if the client has disconnected or there is an error, remove the client from the file descriptor set and close the client socket
                if (r <= 0)
                {
                    sprintf(buf, "server: client %d just left\n", ids[fd]);
                    send_all(fd); // send the message to all clients except the disconnected client and the server socket
                    FD_CLR(fd, &fds); // remove the client socket from the file descriptor set
                    close(fd); // close the client socket
                }
                else
                {
                    // if the client has sent a message, process the message and send it to all clients except the author and the server socket
                    for (int i = 0; i < r; i++)
                    {
                        clients[fd][idx[fd]++] = msg[i]; // add the received character to the client's buffer and increment the client index
                        // if the received character is a newline, terminate the client's buffer and send the message to all clients
                        if (msg[i] == '\n')
                        {
                            clients[fd][idx[fd]] = '\0'; // terminate the client's buffer with a null character
                            sprintf(buf, "client %d: %s", ids[fd], clients[fd]); // create a message indicating the client's id and the message
                            send_all(fd);
                            idx[fd] = 0; // reset the client index to 0 for the next message
                        }
                    }
                }
            }
        }
    }
}
