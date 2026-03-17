/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irc_bonus.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 14:31:43 by ugbrouar          #+#    #+#             */
/*   Updated: 2026/03/13 14:32:27 by ugbrouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cstring>
#include <string>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <map>
#include <csignal>
#include <fcntl.h>
#include <unistd.h>

#include <poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#include <arpa/inet.h>
#include <netdb.h>

#include <cstdlib>


std::vector<std::string>	split_line(std::string line);
std::vector<std::string>	split_cmd(std::string cmd);
