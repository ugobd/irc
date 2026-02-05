#include "../include/server.hpp"

server::server()
{
	_SocketFd = -1;
}

server::server(unsigned int port, std::string password)
{
	_port = port;
	_password = password;
	_SocketFd = -1;
}

server::~server()
{
}

unsigned int server::getport()
{
	return (_port);
}

std::string	server::getpassword()
{
	return (_password);
}

