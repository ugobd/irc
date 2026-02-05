#include "../include/server.hpp"
#include "../include/client.hpp"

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

	server	serv(atoi(av[1]), std::string(av[2]));
}