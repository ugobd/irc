#include "client.hpp"

client::client()
{

}

client::~client()
{
	
}

int	client::getFd()
{
	return (fd);
}

void client::SetFd(int fd)
{
	this->fd = fd;
}

void client::setIpAdd(std::string ipadd)
{
	this->IP = ipadd; 
}