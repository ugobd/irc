#include "../include_bonus/server_bonus.hpp"

void	server::change_mode(std::vector<std::string> cmds, std::vector<channel>::iterator &it, int fd)
{
	if (it == _channels.end())
		send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
	else if (!it->isMember(_clients[fd].getNickName()))
		send_servrep(_clients[fd], "442", it->getName(), ":You're not on that channel");

	else if (cmds.size() == 2)
	{
		std::string msg = ":server 324 " + _clients[fd].getNickName() + ' ' + it->getName() + ' ';
		if (it->getPrivate())
			msg.append("+i");
		if (it->getPrivTopic())
			msg.append("+t");
		if (it->getPassNeed())
			msg.append("+k");
		if (it->getLimit() != -1)
		{
			msg.append("+l ");
			msg.append(ft_itos(it->getLimit()));
		}
		else
			msg.append("-l");
		msg.append("\r\n");
		send(_clients[fd].getFd(), msg.c_str(), msg.size(), 0);
	}

	else if (!it->isOperator(_clients[fd].getNickName()))
		send_servrep(_clients[fd], "482", it->getName(), ":You're not channel operator");

	else if (!cmds[2].compare("+i") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPrivate(1);
	}
	else if (!cmds[2].compare("-i") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPrivate(0);
	}

	else if (!cmds[2].compare("+t") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPrivTopic(1);
	}
	else if (!cmds[2].compare("-t") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPrivTopic(0);
	}
	
	else if (!cmds[2].compare("+k") && cmds.size() == 4)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPassword(cmds[3]);
		it->setPassNeed(1);
	}
	else if (!cmds[2].compare("-k") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setPassNeed(0);
	}

	else if (!cmds[2].compare("+o") && cmds.size() == 4)
	{
		if (!it->isMember(cmds[3]))
			send_servrep(_clients[fd], "441", it->getName(), ":They aren't on that channel");
		else if (!it->isOperator(cmds[3]))
		{
			sendcmd(_clients[fd], cmds, it->getMembers(), 1);
			it->addOperator(get_client(cmds[3]));
			send_servrep(get_client(cmds[3]), "381", it->getName(), ":You are now an operator");
		}
	}
	else if (!cmds[2].compare("-o") && cmds.size() == 4)
	{
		if (!it->isMember(cmds[3]))
			send_servrep(_clients[fd], "441", it->getName(), ":They aren't on that channel");
		else if (it->isOperator(cmds[3]))
		{
			sendcmd(_clients[fd], cmds, it->getMembers(), 1);
			it->supOperator(cmds[3]);
			send_servrep(get_client(cmds[3]), "482", it->getName(), ":You're not operator anymore");
		}
	}

	else if (!cmds[2].compare("+l") && cmds.size() == 4 && std::atoi(cmds[3].c_str()) >= 2)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setLimit(std::atoi(cmds[3].c_str()));
	}
	else if (!cmds[2].compare("-l") && cmds.size() == 3)
	{
		sendcmd(_clients[fd], cmds, it->getMembers(), 1);
		it->setLimit(-1);
	}

	else
		send_servrep(_clients[fd], "421", cmds[0], ":Unknown command");
}



void	server::pars_bot_cmd(std::string cmd, int fd)
{
	if (cmd.empty())
		return ;
	if (cmd[cmd.size() - 1] == '\r')
		cmd.erase(cmd.size() - 1);
	
	std::vector<std::string> cmds = split_cmd(cmd);
	if (cmds.empty() || cmds.size() < 2)
		return ;
	
	std::vector<channel>::iterator it_chanel = _channels.begin();
	for (; it_chanel != _channels.end(); it_chanel++)
	{
		if (!cmds[1].compare(it_chanel->getName()))
			break ;
	}

	if (!cmds[0].compare("SHREK") && cmds.size() == 2)
	{
		if (it_chanel != _channels.end())
		{
			if (it_chanel->isMember("bot"))
			{
				cmds[0] = "PRIVMSG";
				cmds.push_back("\n @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*=#@@+-#+:#*:..-%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*=*==#+::-@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@##*-=--==::+@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%@#=*==#=::#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%-*==#-:-@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%*=----=-:=@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%@@@@%-=+-:::::..:@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%@@@@@@@@@@@@@@@@#+++*%@@@@@@@@@@@@@@@@@%%%##%@@*:........:%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@=:-*+@@@@@@@@@@@@@*+*#*++====--=*#%%@@@#*+===--::::-**-::..=@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@+-::-*+%@@@@@@@@@@%@@@@@@@@%#***#%##%@@#*=-:::::::::::=##--:@@@@@@@#-:-%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@+=-:=*==*@@@@@@@@@@@@@@@@@@%%%%%%###%%%**+++++=====++==-+:.:@@@@@@%-.::=@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%#*=---==+@@@@@@@@@@@%#*+====++*####%*+--------=====+++#++@@@@@@@#:.::-*@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("---:-=-----:---=++*#%@@@@@@@@@@@@@@@@@@@@@@%#+------+%@@@@%*=+*+=-:::-+*#%##*=-:::..::::::--=++%#@@@@==#*+=---=*@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
				cmds.push_back("-----===-------=----======--:::::::--:--+*#%@@@@@---%@@@@%#*#@@@@@*::*#%@@%#*=-::.....::.:::-=+***=-::.......-#@@@@@@@@@@@@@@@@@@@@@@@@@%%%%@@%@@%@\n");
				cmds.push_back("::::::-----:::::::::::::::::::::::::::---===-:-----=@@@@@%+@@@-..:#%=:*@@@@@#+--:..+%@##@@*.:-=++-:::::-+*@@@@@@@@@@@@@@%%%##%%%%%%@@%@@@@%%%######\n");
				cmds.push_back("::::.:::::::::::-::-----:::::::::....:::::::.......+@@@@@@#@@%.:.:=#-=@@@@@@@%+=:.-#+:...*%*.:=+*+-:+#%%%%%%%%%%%%%%%####*********#########%%@%%###\n");
				cmds.push_back(":::::::::::::::::::------=----:::::::::::::::.....:@@@@@@@@%##+::=*#@@@@@@@@@@@%#+-:-....++--=+*##:.=*######********##############***####********++\n");
				cmds.push_back(".....::......::::::::::::::--::::::::....::::::.:.%@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%#*+==---:-==+**##=...:=*****###******++*++=+++++====-===-::::-=---\n");
				cmds.push_back("..................:::............................-@@@@@@@@@@@@@@@@@@@@@@@@@@%%%#*+++**+*********##%.........:-::---::::-----:::----====+++++++*#-::\n");
				cmds.push_back(".................................................%@@@@@@@@@@@@@@@@@@@@@@%%%%%#**+=+++*+=++**#**#*##=..........:=**=-===*%%%#**+++++**%%%%###*#%%==+\n");
				cmds.push_back(".................................................@@@@@@@@@@@@*+%*-=+*#####**++====----=-=+++***#####.............:::*##@@%%%##+--+*#%@%%%%#%*#%%+**\n");
				cmds.push_back("................................................-@@@@@@@@@@%*=+#-:.....::::::::::.....:::=+++***##%#................:=*%%%%%%#*==**#@@@%%%%%#%@#+#*\n");
				cmds.push_back("........................................::......+@@@@@@@@@%*+%@@@@@@@@%*-:::::....::::-::-==++**####...................:-+##%#**+*#%@@%%%%%%#%@#++*\n");
				cmds.push_back(":.:::............:......................:::....:#@@@@@@@@#+*@@@@@@@@@@@%####+=---=====++=--==++*####......................:-+*+==+*##%#%@%%%#%%#=+*\n");
				cmds.push_back("..:......:..:...::................::.::::::.::.:%@@@@@@@%**@@@@@@@@@@@@@@@@@@@@%*++++++++=--==+**###..........................::--=*%%#%@@%##@@#-++\n");
				cmds.push_back(".........:..:...::.................:::::::::::::@@@@@@@%**@@@@@@@@@@@@@@@@@@@@@@@#*******+=--==+***#............:..................-=+#@%%%#%@@#-+=\n");
				cmds.push_back(":::......::.:....::................:::::::-:--::@@@@@@@#*%@@@@@@@@@@@@@@@@@@@@@@%#********=--==+***#............:....................:=##%%#%@@#=*+\n");
				cmds.push_back("::-::....:::::...:::...............::::---=-:::*@@@@@@@##@@@#=-:::::::--=+++++=-:::::-=+**+=-==+**#*.....................::............:-=**#@%*-*#\n");
				cmds.push_back(":---=:...:::::...::::......:::.....:::----:::#@@@@@@@@%#@@*:....:.....::::..:::..........-+=-==+**#*-...................::::.............:::+##=-+*\n");
				cmds.push_back("::.-=-:...:::::..::::.....::::::::::-+**-..=@@@@@@@@@@%#@#:...............................:=--=+**#*+:..................:::.................:-:.:=+\n");
				cmds.push_back(".::++=::::::::::.::::....:::::::=***##++-.#@@@@@@@@@@@%%@:.................................=-==++***+=................:+#+-.......................:\n");
				cmds.push_back("-:.=+=:::::..:.:.::::...:::....-=+*##*==.*@@@@@@@@@@@@%%#:.................................--=+++**+++:................-#@@@@*.....................\n");
				cmds.push_back("=--:.-::::::.::...:::...-:....:-=+#*==-:+@@@@@@@@@@@@%#@*:.................................--=++***=++-................-*%%%@@@@+..................\n");
				cmds.push_back("--:--::::::--:.....:-*@@@:....:==+#*=-::%@@@@@@@@@@@@%#%*:..:..............................=-=++**++++-................:*%%%%%@@@@#................\n");
				cmds.push_back("..-+=-:::::-=-:.:.:#@@@@%:....:==++=:--.%@@@@@@@@@@@@%##*-..*@#:.....................:=...:--=++++=+++-.................+#%%%%%%@@@@*..............\n");
				cmds.push_back("...=+=-::=----::.-@@@@@@%:....:-===--=:.#@@@@@@@@@@@@@###+-:-@@@=...:::::::::::...:-=++..:--==+===++++-................:*%%%%%%%@@@@@@=............\n");
				cmds.push_back(":...:=--::----::*@@@@@@@@:...:--======:.+@@@@@@@@@@@@@%##%#*==@@#=::-=++==--::::=@@@*:..:=--=======++=-................:*#%%%%%%%%@@@@@*...........\n");
				cmds.push_back("=+...:===:---:-#@@@@@@@@%:...:--===-==:.-@@@@@@@@@@@@@@@%@@%%##%@@@@@#+**#%%%%@@@@*=::--==-====+++++==-................:*#%%%%%%%%%@@@@@#..........\n");
				cmds.push_back("+=+...:==-:-:-+@@@@@@@@@@:..::=--==-:==::@@@@@@@@@@@@@@@@@@@@%%%%%%#@@@@@@@@@*#@*=::-=+==---=+++++++==:................-###%%%%%%%%%%@@@@#.........\n");
				cmds.push_back("-+*=...-+=:--=@@@@@@@@@@@+..:--::-+-:....*@@@%@@@@@@@@@@@@@@@@@%%%%*=--:::::::::--=====----=++++++=+==.................+#%%%%%%%%%%%%%@@@@=........\n");
				cmds.push_back("==++-:.:++=:=*@@@@@@@@@@@#:::-:::-:--:-=:=@@@@@@@@@@@@@@@@@@@@%%%%%%%%%%#*+====++==------==++++++++=+=.................+##%%%%%%%%%%%%%%@@@:.......\n");
				cmds.push_back("+:+++:.:+++::#%%@@@@@@@@@#::--::-::-:::::.*@@@@@%@@@@@@@@@@@@@@%+==--==++++==------------=+++++++++*+:.................+#%%###%%%%%%%%%%@@@*.......\n");
				cmds.push_back("..+++:..+*+::%%%%%%%%%%%%*:::::::::::::-=:.*@@@@@%@@@@@@@@@@%%@@@%+-:::::::::::---------===+++=++***=..................+#######%%%%%%%%%@@@@:......\n");
				cmds.push_back("..=+=..:**+:-@%%%%%%%%###=...:::.:::::::--:.*@@@@@##@@@@@@@@@%%#*+=---::::-------:::--=====++=++****:..................=#########%%%%%%%@@@@#......\n");
				cmds.push_back("::++-.::**=..@%%%%#######-.......:..:-:...:::=%@@@@@@@@@@@@@@%%%#**+=-::::::::::::----=====+++++***....................-*###########%%%%@@@@@+.....\n");
				sendcmd(_clients[0], cmds, it_chanel->getMembers(), 1);
			}
			else
				send_servrep(_clients[fd], "421", cmds[0], ":Unknown command");
		}
		else
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
	}

	else if (!cmds[0].compare("RURO") && cmds.size() == 2)
	{
		if (it_chanel != _channels.end())
		{
			if (it_chanel->isMember("bot"))
			{
				if (it_chanel->getMembers().size() >= 3)
				{
					int	random = 0;
					while (random == 0)
					{
						srand(time(0));
						random = rand() % it_chanel->getMembers().size();
					}
					cmds[0] = "KICK";
					cmds.push_back(it_chanel->getMembers()[random].getNickName());
					sendcmd(_clients[0], cmds, it_chanel->getMembers(), 1);
					it_chanel->supMember(it_chanel->getMembers()[random].getNickName());
				}
			}
			else
				send_servrep(_clients[fd], "421", cmds[0], ":Unknown command");
		}
		else
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
	}

	else
		send_servrep(_clients[fd], "421", cmds[0], ":Unknown command");
}



void	server::pars_channel_cmd(std::string cmd, int fd)
{
	if (cmd.empty())
		return ;
	if (cmd[cmd.size() - 1] == '\r')
		cmd.erase(cmd.size() - 1);

	std::vector<std::string> cmds = split_cmd(cmd);
	if (cmds.empty() || cmds.size() < 2)
		return ;
	
	std::vector<channel>::iterator it_chanel = _channels.begin();
	for (; it_chanel != _channels.end(); it_chanel++)
	{
		if (!cmds[1].compare(it_chanel->getName()))
			break ;
	}

	if (!cmds[0].compare("JOIN") && (cmds.size() == 2 || cmds.size() == 3))
	{
		if (it_chanel == _channels.end() && cmds.size() == 2)
		{
			if (cmds[1][0] != '#')
				send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
			else
			{
				_channels.push_back(channel(cmds[1]));
				_channels[_channels.size() - 1].addOperator(_clients[0]);
				_channels[_channels.size() - 1].addMember(_clients[0]);
				_channels[_channels.size() - 1].addOperator(_clients[fd]);
				_channels[_channels.size() - 1].addMember(_clients[fd]);
				sendcmd(_clients[fd], cmds, _channels[_channels.size() - 1].getMembers(), 1);
				sendcmd(_clients[0], cmds, _channels[_channels.size() - 1].getMembers(), 1);
			}
		}

		else if (it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "443", it_chanel->getName(), ":Already on channel");
		else if (it_chanel->getLimit() == static_cast<int>(it_chanel->getMembers().size()))
			send_servrep(_clients[fd], "471", it_chanel->getName(), ":Cannot join channel (+l)");
		else if (it_chanel->getPrivate())
		{
			if (it_chanel->isInvited(_clients[fd].getNickName()))
			{
				if (it_chanel->getPassNeed() && cmds.size() == 3)
				{
					if (!it_chanel->getPassword().compare(cmds[2]))
					{
						it_chanel->addMember(_clients[fd]);
						it_chanel->supInvited(_clients[fd].getNickName());
						sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
					}
					else
						send_servrep(_clients[fd], "475", it_chanel->getName(), ":Cannot join channel (+k)");
				}
				else if (it_chanel->getPassNeed() && cmds.size() == 2)
					send_servrep(_clients[fd], "475", it_chanel->getName(), ":Cannot join channel (+k)");
				else if (!it_chanel->getPassNeed() && (cmds.size() == 2 || cmds.size() == 3))
				{
					it_chanel->addMember(_clients[fd]);
					it_chanel->supInvited(_clients[fd].getNickName());
					sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
				}
			}
			else
				send_servrep(_clients[fd], "473", it_chanel->getName(), ":Cannot join channel (+i)");
		}
		else
		{
			if (it_chanel->getPassNeed() && cmds.size() == 3)
			{
				if (!it_chanel->getPassword().compare(cmds[2]))
				{
					it_chanel->addMember(_clients[fd]);
					sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
				}
				else
					send_servrep(_clients[fd], "475", it_chanel->getName(), ":Cannot join channel (+k)");
			}
			else if (it_chanel->getPassNeed() && cmds.size() == 2)
				send_servrep(_clients[fd], "475", it_chanel->getName(), ":Cannot join channel (+k)");
			else if (!it_chanel->getPassNeed() && (cmds.size() == 2 || cmds.size() == 3))
			{
				it_chanel->addMember(_clients[fd]);
				sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
			}
		}
	}

	else if (!cmds[0].compare("PRIVMSG") && cmds.size() == 3)
	{
		std::map<int, client>::iterator it_client = _clients.begin();
		for (; it_client != _clients.end(); it_client++)
		{
			if (!cmds[1].compare(it_client->second.getUserName()))
				break ;
		}
		if (it_chanel != _channels.end())
		{
			if (it_chanel->isMember(_clients[fd].getNickName()))
				sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 0);
			else if (it_client != _clients.end())
				sendcmd(_clients[fd], cmds, it_client->second);
			else
				send_servrep(_clients[fd], "406", cmds[1], ":There was no such nickname");
		}
		else if (it_client != _clients.end())
		{
			if (it_client->second.getUserName().compare(_clients[fd].getUserName()))
				sendcmd(_clients[fd], cmds, it_client->second);
		}
		else
			send_servrep(_clients[fd], "401", cmds[1], ":No such nick/channel");
	}

	else if (!cmds[0].compare("KICK") && (cmds.size() == 3 || cmds.size() == 4))
	{
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
		if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else if (it_chanel->isMember(cmds[2]))
		{
			if (it_chanel->isOperator(_clients[fd].getNickName()))
			{
				sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
				it_chanel->supMember(cmds[2]);
			}
			else
				send_servrep(_clients[fd], "482", it_chanel->getName(), ":You're not channel operator");
		}
		else
		{
			std::string	msg = cmds[2] + ' ' + it_chanel->getName();
			send_servrep(_clients[fd], "441", msg, ":They aren't on that channel");
		}
	}

	else if (!cmds[0].compare("INVITE") && cmds.size() == 3)
	{
		it_chanel = _channels.begin();
		for (; it_chanel != _channels.end(); it_chanel++)
		{
			if (!cmds[2].compare(it_chanel->getName()))
				break ;
		}
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[2], ":No such channel");
		else if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else if (it_chanel->isMember(cmds[1]))
		{
			std::string	msg = cmds[1] + ' ' + it_chanel->getName();
			send_servrep(_clients[fd], "443", msg, ":Already on channel");
		}
		else if (!cmds[1].compare("bot"))
		{
			it_chanel->addMember(_clients[0]);
			std::vector<std::string>	msg;
			msg.push_back("JOIN #test");
			sendcmd(_clients[0], msg, it_chanel->getMembers(), 1);
		}
		else if (isClient(cmds[1]))
		{
			it_chanel->addInvited(cmds[1]);
			sendcmd(_clients[fd], cmds, get_client(cmds[1]));
		}
		else
		{
			std::string	msg = cmds[1] + ' ' + it_chanel->getName();
			send_servrep(_clients[fd], "431", msg, ":No such nickname");
		}
	}

	else if (!cmds[0].compare("TOPIC") && cmds.size() == 2)
	{
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
		else if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else
		{
			if (it_chanel->getTopic().empty())
				send_servrep(_clients[fd], "331", it_chanel->getName(), ":No topic is set");
			else
				send_servrep(_clients[fd], "332", it_chanel->getName(), it_chanel->getTopic());
		}
	}

	else if (!cmds[0].compare("TOPIC") && cmds.size() == 3)
	{
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
		else if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else if (it_chanel->getPrivTopic())
		{
			if (it_chanel->isOperator(_clients[fd].getNickName()))
			{
				sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
				it_chanel->setTopic(cmds[2]);
			}
			else
				send_servrep(_clients[fd], "482", it_chanel->getName(), ":You're not channel operator");
		}
		else
		{
			sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
			it_chanel->setTopic(cmds[2]);
		}
	}

	else if (!cmds[0].compare("PART") && (cmds.size() == 2 || cmds.size() == 3))
	{
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
		else if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else
		{
			sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
			it_chanel->supMember(_clients[fd].getNickName());
		}
	}

	else if (!cmds[0].compare("MODE") && cmds.size() >= 2)
		change_mode(cmds, it_chanel, fd);
	
	else if (!cmds[0].compare("BAN") && (cmds.size() == 3 || cmds.size() == 4))
	{
		if (it_chanel == _channels.end())
			send_servrep(_clients[fd], "403", cmds[1], ":No such channel");
		if (!it_chanel->isMember(_clients[fd].getNickName()))
			send_servrep(_clients[fd], "442", it_chanel->getName(), ":You're not on that channel");
		else if (it_chanel->isMember(cmds[2]))
		{
			if (it_chanel->isOperator(_clients[fd].getNickName()))
			{
				sendcmd(_clients[fd], cmds, it_chanel->getMembers(), 1);
				
				it_chanel->supMember(cmds[2]);
			}
			else
				send_servrep(_clients[fd], "482", it_chanel->getName(), ":You're not channel operator");
		}
		else
		{
			std::string	msg = cmds[2] + ' ' + it_chanel->getName();
			send_servrep(_clients[fd], "441", msg, ":They aren't on that channel");
		}
	}
	else
		pars_bot_cmd(cmd, fd);
}
