/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:33:49 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:33:59 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/client_bonus.hpp"

client::client()
{
	_NickName = "<no_nick>";
	_UserName = "<no_user>";
	_pass_ok = 0;
	_user_ok = 0;
	_nick_ok = 0;
	_fd = 0;
}

client::~client()
{
	
}

int	client::getFd()
{
	return (_fd);
}

int	client::getIndex()
{
	return (_index);
}

std::string	client::getIP()
{
	return (_IP);
}

std::string    client::getNickName()
{
    return (_NickName);
}

std::string    client::getUserName()
{
    return (_UserName);
}

bool	client::getPassOk()
{
	return (_pass_ok);
}

bool	client::getUserOk()
{
	return (_user_ok);
}

bool	client::getNickOk()
{
	return (_nick_ok);
}

bool	client::getVerified()
{
	return (_pass_ok && _user_ok && _nick_ok);
}

void	client::setIndex(std::map<int, client> _clients)
{
	int	min = 1;

	for (std::map<int, client>::iterator it = _clients.begin(); it != _clients.end(); it++)
	{
		if (min == it->second.getIndex())
		{
			min++;
			it = _clients.begin();
		}
	}
	_index = min;
}

void client::SetFd(int fd)
{
	_fd = fd;
}

void client::setIPAdd(std::string ipadd)
{
	_IP = ipadd; 
}

void client::setUserName(std::string name)
{
	_UserName = name;
}

void client::setNickName(std::string name)
{
	_NickName = name;
}

void client::setPassOk(bool x)
{
	_pass_ok = x;
}

void client::setUserOk(bool x)
{
	_user_ok = x;
}

void client::setNickOk(bool x)
{
	_nick_ok = x;
}
