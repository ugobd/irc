#pragma once

#include <iostream>
#include <map>
#include <sys/socket.h>
#include <netdb.h>
#include <vector>
#include <client.hpp>


class server
{
	public:
		server();
		~server();

	private:
		unsigned int port;
		std::string password;
		int SocketFd
		std::vector<client> clients

};