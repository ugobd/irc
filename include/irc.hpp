#pragma once

#include <string>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <map>
#include <csignal>

#include <fcntl.h>
#include <unistd.h>

// poll
#include <poll.h>

// socket, setsockopt, getsockname, bind, connect, listen, accept, sned, recv, lseek, 
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

// htons, htonl, ntohs, ntohl
#include <arpa/inet.h>

// getprotobyname, gethostbyname, getaddrinfo, freeaddrinfo
#include <netdb.h>

// inet_addr, inet_ntoa, inet_ntop, fstat