/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_bonus.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:31:36 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:33:17 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "client_bonus.hpp"

class channel
{
	public:
		channel(std::string name);
		~channel();

		std::string			getName();
		std::string			getTopic();
		std::string			getPassword();
		bool				getPrivate();
		bool				getPassNeed();
		bool				getPrivTopic();
		int					getLimit();
		std::vector<client>	getMembers();
		std::vector<client>	getOperator();

		void	setName(std::string name);
		void	setTopic(std::string topic);
		void	setPassword(std::string pass);
		void	setPrivate(bool priv);
		void	setPassNeed(bool pneed);
		void	setPrivTopic(bool ptopic);
		void	setLimit(int lim);

		void	addMember(client member);
		void	addOperator(client op);
		void	addInvited(std::string inv);

		void	supMember(std::string name);
		void	supOperator(std::string name);
		void	supInvited(std::string inv);
		
		bool	isMember(std::string name);
		bool	isOperator(std::string name);
		bool	isInvited(std::string name);

	private:
		std::string	_name;
		std::string	_topic;
		std::string	_password;

		std::vector<client>			_operator;
		std::vector<client>			_members;
		std::vector<std::string>	_invited;

		bool		_private;
		bool		_pass_need;
		bool		_priv_topic;

		int			_lim;
};

void	sendcmd(client sender, std::vector<std::string> cmd, std::vector<client> target, bool resend);
void	sendcmd(client sender, std::vector<std::string> cmd, client target);
void	send_servrep(client target, std::string code, std::string channel, std::string arg);
void	send_servrep(client target, std::string code, std::string arg);

std::string	ft_itos(int num);
