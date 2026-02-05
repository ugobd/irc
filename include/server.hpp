#pragma once

#include "client.hpp"

class server
{
	public:
		server();
		server(unsigned int port, std::string password);
		~server();

		void	serverSocketInit();
		void	acceptRequest();
		void	StoreClientData();

		unsigned int	getport();
		std::string		getpassword();

	private:

		unsigned int 				_port;
		std::string					_password;
		
		int 						_SocketFd;
		static bool 				_signal;
		std::vector<client>			_clients;
		std::vector<struct pollfd>	_fds;

};