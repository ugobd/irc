/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_client_bonus.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:39:51 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:40:24 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/server_bonus.hpp"

std::vector<std::string>	split_line(std::string line)
{
	std::istringstream			stream(line);
	std::string					buf;
	std::vector<std::string>	cmds;

	while (std::getline(stream, buf, '\n'))
	{
		if (!buf.empty())
			cmds.push_back(buf);
	}
		
	return (cmds);
}

std::vector<std::string>	split_cmd(std::string cmd)
{
	std::istringstream			stream(cmd);
	std::string					buf;
	std::vector<std::string>	cmds;

	while (std::getline(stream, buf, ' '))
	{
		if (!buf.empty())
		{
			if (buf[0] == ':')
			{
				cmds.push_back(buf.substr(0, buf.size()));
				break;
			}
			cmds.push_back(buf);
		}
	}
	std::vector<std::string>::iterator it = cmds.end();
	it--;
	while (std::getline(stream, buf, ' '))
	{
		if (!buf.empty())
		{
			it->append(" ");
			it->append(buf);
		}
		else
			it->append(" ");
	}

	return (cmds);
}

void	server::pars_client_cmd(std::string cmd, int fd)
{
	if (cmd.empty())
		return ;
	if (cmd[cmd.size() - 1] == '\r')
		cmd.erase(cmd.size() - 1);

	std::vector<std::string> cmds = split_cmd(cmd);
	if (cmds.empty())
		return ;

	if (!cmds[0].compare("PASS") && cmds.size() == 2 && !_clients[fd].getPassOk())
	{
		if (_password.compare(cmds[1]))
			send_servrep(_clients[fd], "464", ":Password incorrect");
		else
			_clients[fd].setPassOk(true);
	}
	else if (!cmds[0].compare("USER") && (cmds.size() == 2 || cmds.size() >= 5))
	{
		_clients[fd].setUserName(cmds[1]);
		_clients[fd].setUserOk(1);
	}
	else if (!cmds[0].compare("NICK") && cmds.size() == 2 && !_clients[fd].getNickOk())
	{
		bool	err = 0;
		for (std::map<int, client>::iterator it = _clients.begin(); it != _clients.end(); ++it)
		{
			if (it->second.getNickName() == cmds[1])
			{
				send_servrep(_clients[fd], "433", cmds[1], ":Nickname is already in use");
				err = 1;
				break ;
			}
		}
		if (cmds[1][0] == '#')
			send_servrep(_clients[fd], "432", cmds[1], ":Erroneus nickname");
		else if (!err)
		{
			_clients[fd].setNickName(cmds[1]);
			_clients[fd].setNickOk(1);
		}
	}
	else if (!cmds[0].compare("QUIT") && (cmds.size() == 1 || cmds.size() == 2))
		ClearClient(fd);
	else if (_clients[fd].getVerified())
		pars_channel_cmd(cmd, fd);
	else
		send_servrep(_clients[fd], "421", cmds[0], ":Unknown command");
}
