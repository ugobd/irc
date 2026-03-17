/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:31:48 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:32:14 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "channel_bonus.hpp"

class server
{
	public:
		server(unsigned int port, std::string password);
		~server();

		void		ClearClient(int fd);
		void		CloseFds();
		static void	signalHandler(int signum);
		int			acceptRequest();
		void		StoreClientData(int fd);
		void		servSocket();
		void		serverInit();
		int			JoinBot();

		unsigned int	getport();
		std::string		getpassword();

		bool	isClient(std::string name);
		client	get_client(std::string name);

		void	pars_client_cmd(std::string cmd, int fd);
		void	pars_channel_cmd(std::string cmd, int fd);
		void	pars_bot_cmd(std::string cmd, int fd);
		void	change_mode(std::vector<std::string> cmds, std::vector<channel>::iterator &it, int fd);

	private:
		unsigned int 				_port;
		std::string					_password;
		int 						_SocketFd;

		static bool 				_signal;
		std::map<int, client>		_clients;
		std::vector<struct pollfd>	_fds;

		std::vector<channel>		_channels;
};
