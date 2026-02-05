#pragma once

#include "irc.hpp"

class client
{
	public:
		client();
		~client();

		int			getFd();
		std::string	getIP();

		void	SetFd(int fd);
		void	setIPAdd(std::string ipadd);

	private:
		int			_fd;
		std::string	_IP;
};