/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 17:45:37 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:41:52 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/server_bonus.hpp"

bool server::_signal = false;

server::server(unsigned int port, std::string password)
{
	_port = port;
	_password = password;
	_SocketFd = -1;
}

server::~server() {}

void server::servSocket()
{
	struct sockaddr_in info;
	pollfd newpoll;

	info.sin_family = AF_INET;
	info.sin_port = htons(this->_port);
	info.sin_addr.s_addr = INADDR_ANY;

	_SocketFd = socket(AF_INET, SOCK_STREAM, 0);
	if (_SocketFd == -1)
		throw(std::runtime_error("failed to create serv"));

	int tmp = 1;
	if(setsockopt(_SocketFd, SOL_SOCKET, SO_REUSEADDR, &tmp, sizeof(tmp)) == -1)
		throw(std::runtime_error("fail to set option (SO_REUSEADDR)"));
	if (fcntl(_SocketFd, F_SETFL, O_NONBLOCK) == -1)
		throw(std::runtime_error("failed to set opion (O_NONBLOCK)"));
	if (bind(_SocketFd, (struct sockaddr *)&info, sizeof(info)) == -1)
		throw(std::runtime_error("failed to bind socket"));
	if (listen(_SocketFd, SOMAXCONN) == -1)
		throw(std::runtime_error("failed to listen()"));

	newpoll.fd = _SocketFd;
	newpoll.events = POLLIN;
	newpoll.revents = 0;
	_fds.push_back(newpoll);
}

unsigned int server::getport()
{
	return (_port);
}

std::string	server::getpassword()
{
	return (_password);
}

void server::signalHandler(int signum)
{
	(void) signum;
	std::cout << std::endl;
	server::_signal = true;
}

void	server::ClearClient(int fd)
{
	std::cout << "Client " << _clients[fd].getIndex() << " Disconnected" << std::endl;
	for (std::vector<channel>::iterator it = _channels.begin(); it < _channels.end(); it++)
	{
		if (it->isMember(_clients[fd].getNickName()))
			it->supMember(_clients[fd].getNickName());
		if (it->isInvited(_clients[fd].getNickName()))
			it->supInvited(_clients[fd].getNickName());
		if (it->isOperator(_clients[fd].getNickName()))
			it->supOperator(_clients[fd].getNickName());
	}

	for (size_t i = 0; i < _fds.size(); i++)
	{
		if (_fds[i].fd == fd)
		{
			close(fd);
			_fds.erase(_fds.begin() + i);
			break ;
		}
	}
	for (std::map<int, client>::iterator it = _clients.begin(); it != _clients.end(); it++)
	{	
		if (it->second.getFd() == fd)
		{
			_clients.erase(it);
			break ;
		}
	}
}

void 	server::CloseFds()
{
	for (std::map<int, client>::iterator it = ++(_clients.begin()); it != _clients.end(); it++)
	{
		std::cout << "Client " << it->second.getIndex() << " Disconnected" << std::endl;
		close (it->second.getFd());
	}
	if (_SocketFd != -1)
	{
		std::cout << "Server Disconnected" << std::endl;
		close (_SocketFd);
	}
}

int	server::JoinBot()
{
	client bot;
	pollfd newPoll;
	std::string buffer;

	bot.setNickName("bot");
	bot.setUserName("bot");
	newPoll.events = POLLIN;
	newPoll.revents = 0;

	bot.setIndex(_clients);
	bot.setIPAdd("127.0.0.1");
	_clients.insert(std::make_pair(0, bot));	
	
	std::cout << "bot " << bot.getIndex() << " Connected" << std::endl;
	return (0);
}

void server::serverInit()
{
	servSocket();
	std::cout << "Server Connected" << std::endl;

	JoinBot();

	while (_signal == false)
	{
		if ((poll(&_fds[0], _fds.size(), -1) == -1) && server::_signal == false)
			throw(std::runtime_error("poll failed"));
		for (size_t i = 0; i < _fds.size(); i++)
		{
			if (_fds[i].revents & POLLIN)
			{
				if (_fds[i].fd == _SocketFd)
					acceptRequest();
				else
					StoreClientData(i);
			}
		}
	}
	CloseFds();
}

int	server::acceptRequest()
{
	client cli;
	sockaddr_in cliadd;
	pollfd newPoll;
	socklen_t len = sizeof(cliadd);
	std::string buffer;

	int inFd = accept(_SocketFd, (sockaddr *)&cliadd, &len);
	if (inFd == -1)
	{
		std::cout << "accept() failed" << std::endl;
		return (1);
	}
	if (fcntl(inFd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cout << "fcntl() failed" << std::endl;
		return (1);
	}

	newPoll.fd = inFd;
	newPoll.events = POLLIN;
	newPoll.revents = 0;

	cli.setIndex(_clients);
	cli.SetFd(inFd);
	cli.setIPAdd(inet_ntoa(cliadd.sin_addr));
	_clients.insert(std::make_pair(inFd, cli));
	
	_fds.push_back(newPoll);
	std::cout << "Client " << cli.getIndex() << " Connected" << std::endl;
	return (0);
}

void	server::StoreClientData(int i)
{
	char	buff[1024];
	int		fd = _fds[i].fd;	
	
	std::memset(buff, 0, sizeof(buff));
	ssize_t bytes = recv(fd, buff, sizeof(buff) - 1, 0);
	if (bytes <= 0)
	{
		ClearClient(fd);
		close(fd);
	}
	else
	{
		buff[bytes] = 0;
		std::vector<std::string> cmds = split_line(static_cast<std::string>(buff));
		for (std::vector<std::string>::iterator it = cmds.begin(); it != cmds.end(); it++)
			pars_client_cmd(*it, fd);
	}
}
