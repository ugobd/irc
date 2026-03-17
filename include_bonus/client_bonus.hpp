/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:31:39 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:32:35 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "irc_bonus.hpp"

class client
{
	public:
		client();
		~client();

		int			getIndex();
		int			getFd();
		std::string	getIP();
		std::string getUserName();
		std::string getNickName();
		bool		getPassOk();
		bool		getUserOk();
		bool		getNickOk();
		bool		getVerified();

		void	setIndex(std::map<int, client> _clients);
		void	SetFd(int fd);
		void	setIPAdd(std::string ipadd);
		void	setUserName(std::string UserName);
		void	setNickName(std::string NickName);
		void	setPassOk(bool x);
		void	setUserOk(bool x);
		void	setNickOk(bool x);

	private:
		std::string	_UserName;
		std::string	_NickName;
		int			_index;
		int			_fd;
		std::string	_IP;
		
		bool	_pass_ok;
		bool	_user_ok;
		bool	_nick_ok;
};
