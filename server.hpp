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
		void serverInit();
		void serverSocketInit();
		void acceptRequest();
		void StoreClientData();

	private:

		unsigned int port;
		std::string password;
		int SocketFd;
		static bool signal;
		std::vector<client> clients;
		std::vector<struct pollfd> fds;

};