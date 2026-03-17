/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 15:38:24 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/02/14 12:25:18 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include_bonus/server_bonus.hpp"
#include "../include_bonus/client_bonus.hpp"

int	error(std::string err)
{
	std::cout << "Error:" << std::endl << err << std::endl;
	return (1);
}

int main (int ac, char **av)
{
	if (ac != 3)
		return (error("Invalid Format: ./ircserv <port> <password>"));
	if (atoi(av[1]) < 1024 || atoi(av[1]) > 65535)
		return (error("Invalid Port: it must be between 1024 and 65535"));

	server serv(atoi(av[1]), std::string(av[2]));

	try
	{
		signal(SIGINT, server::signalHandler);
		signal(SIGQUIT, server::signalHandler);
		serv.serverInit();
	}
	catch(const std::exception& e)
	{
		serv.CloseFds();
		std::cerr << e.what() << std::endl;
	}
	return (0);
}
