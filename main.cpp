#include "server.hpp"
#include "client.hpp"

int main (int argc, char **argv)
{
	if (argc != 3)
	{
		std::cout << "Invalid Format : ./IRC <port> <password>" << std::endl;
		return (1);
	}
	if (atoi(argv[1]) > 65535 || atoi(argv[1]) < 1024)
	{
		std::cout << "port must be between 1024 and 65535" << std::endl;
		return (1);		
	}
}