/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_channel_utils.cpp                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 12:06:03 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 12:12:30 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/server.hpp"

bool	server::isClient(std::string name)
{
	for (std::map<int, client>::iterator it = _clients.begin(); it != _clients.end(); ++it)
	{
		if (!it->second.getNickName().compare(name))
			return (1);
	}
	return (0);
}

client	server::get_client(std::string name)
{
	std::map<int, client>::iterator it = _clients.begin();

	for (; it != _clients.end(); ++it)
	{
		if (!it->second.getNickName().compare(name))
			break ;
	}
	return (it->second);
}

void	sendcmd(client sender, std::vector<std::string> cmd, std::vector<client> target, bool resend)
{
	std::string	msg = ":" + sender.getNickName() +
					  "!" + sender.getUserName() +
					  "@" + sender.getIP();
	for (std::vector<std::string>::iterator it = cmd.begin(); it != cmd.end(); it++)
	{
		msg.append(" ");
		msg.append(*it);
	}
	msg.append("\r\n");
	for (std::vector<client>::iterator it = target.begin(); it != target.end(); it++)
	{
		if (!resend && !it->getNickName().compare(sender.getNickName()))
			continue ;
		send(it->getFd(), msg.c_str(), msg.size(), 0);
	}
}

void	sendcmd(client sender, std::vector<std::string> cmd, client target)
{
	std::string	msg = ":" + sender.getNickName() +
					  "!" + sender.getUserName() +
					  "@" + sender.getIP();
	for (std::vector<std::string>::iterator it = cmd.begin(); it != cmd.end(); it++)
	{
		msg.append(" ");
		msg.append(*it);
	}
	msg.append("\r\n");
	send(target.getFd(), msg.c_str(), msg.size(), 0);
}

void	send_servrep(client target, std::string code, std::string channel, std::string arg)
{
	std::string msg = ":server " + code +
					  ' ' + target.getNickName() + 
					  ' ' + channel + 
					  ' ' + arg + "\r\n";
	send(target.getFd(), msg.c_str(), msg.size(), 0);
}

void	send_servrep(client target, std::string code, std::string arg)
{
	std::string msg = ":server " + code +
					  ' ' + target.getNickName() +
					  ' ' + arg + "\r\n";
	send(target.getFd(), msg.c_str(), msg.size(), 0);
}

std::string	ft_itos(int num)
{
	std::string	res = "";

	while (num >= 10)
	{
		res = static_cast<char>((num % 10) + 48) + res;
		num = num / 10;
	}
	res = static_cast<char>((num % 10) + 48) + res;
	return (res);
}
