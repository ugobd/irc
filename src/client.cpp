#include "../include/client.hpp"

client::client()
{

}

client::~client()
{
	
}

int	client::getFd()
{
	return (_fd);
}

std::string	client::getIP()
{
	return (_IP);
}

void client::SetFd(int fd)
{
	_fd = fd;
}

void client::setIPAdd(std::string ipadd)
{
	_IP = ipadd; 
}