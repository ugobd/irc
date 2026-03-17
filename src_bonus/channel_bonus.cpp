/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_bonus.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:33:25 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:33:34 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/channel_bonus.hpp"

channel::channel(std::string name)
{
	_name = name;
	_private = 0;
	_pass_need = 0;
	_priv_topic = 0;
	_lim = -1;
	_topic = "";
}

channel::~channel()
{
}

std::string	channel::getName()
{
	return (_name);
}

std::string	channel::getTopic()
{
	return (_topic);
}

std::string	channel::getPassword()
{
	return (_password);
}

bool		channel::getPrivate()
{
	return (_private);
}

bool		channel::getPassNeed()
{
	return (_pass_need);
}

bool		channel::getPrivTopic()
{
	return (_priv_topic);
}

int			channel::getLimit()
{
	return (_lim);
}

std::vector<client>	channel::getMembers()
{
	return (_members);
}

std::vector<client>	channel::getOperator()
{
	return (_operator);
}

void	channel::setName(std::string name)
{
	_name = name;
}

void	channel::setTopic(std::string topic)
{
	_topic = topic;
}

void	channel::setPassword(std::string pass)
{
	_password = pass;
}

void	channel::setPrivate(bool priv)
{
	_private = priv;
}

void	channel::setPassNeed(bool pneed)
{
	_pass_need = pneed;
}

void	channel::setPrivTopic(bool ptopic)
{
	_priv_topic = ptopic;
}

void	channel::setLimit(int lim)
{
	_lim = lim;
}

void	channel::addMember(client member)
{
	_members.push_back(member);
}

void	channel::addOperator(client op)
{
	_operator.push_back(op);
}

void	channel::addInvited(std::string inv)
{
	_invited.push_back(inv);
}

bool	channel::isMember(std::string name)
{
	for (std::vector<client>::iterator it = _members.begin(); it != _members.end(); it++)
	{
		if (!name.compare(it->getNickName()))
			return (1);
	}
	return (0);
}

bool	channel::isOperator(std::string name)
{
	for (std::vector<client>::iterator it = _operator.begin(); it != _operator.end(); it++)
	{
		if (!name.compare(it->getNickName()))
			return (1);
	}
	return (0);
}

bool	channel::isInvited(std::string name)
{
	for (std::vector<std::string>::iterator it = _invited.begin(); it != _invited.end(); it++)
	{
		if (!name.compare(*it))
			return (1);
	}
	return (0);
}

void	channel::supMember(std::string name)
{
	for (std::vector<client>::iterator it = _members.begin(); it != _members.end(); it++)
	{
		if (!name.compare(it->getNickName()))
		{
			_members.erase(it);
			return ;
		}
	}
}

void	channel::supOperator(std::string name)
{
	for (std::vector<client>::iterator it = _operator.begin(); it != _operator.end(); it++)
	{
		if (!name.compare(it->getNickName()))
		{
			_operator.erase(it);
			return ;
		}
	}
}

void	channel::supInvited(std::string inv)
{
	for (std::vector<std::string>::iterator it =_invited.begin(); it != _invited.end(); it++)
	{
		if (!inv.compare(*it))
		{
			_invited.erase(it);
			return ;
		}
	}
}
