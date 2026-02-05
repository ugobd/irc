#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <csignal>

class client
{
	public:
		client();
		~client();
		int getFd();

		void SetFd(int fd);
		void setIpAdd(std::string ipadd);

	private:
		int fd;
		std::string IP;
};