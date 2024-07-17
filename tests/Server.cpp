#include "Server.hpp"

/*
** ------------------------------- CONSTRUCTOR --------------------------------
*/

Server::Server()
{
}

Server::Server( const Server & src )
{
}


/*
** -------------------------------- DESTRUCTOR --------------------------------
*/

Server::~Server()
{
}


/*
** --------------------------------- OVERLOAD ---------------------------------
*/

Server &				Server::operator=( Server const & rhs )
{
	//if ( this != &rhs )
	//{
		//this->_value = rhs.getValue();
	//}
	return *this;
}

std::ostream &			operator<<( std::ostream & o, Server const & i )
{
	//o << "Value = " << i.getValue();
	return o;
}


/*
** --------------------------------- METHODS ----------------------------------
*/

void	Server::start()
{
	std::cout << "Server started" << std::endl;
	_createserver();
}


void Server::_createserver()
{
    int socketFd;
    struct sockaddr_in serverAdresse;
	int op = 1;
    socketFd = socket(PF_INET, SOCK_STREAM, 0);
    if (socketFd < 0) {
        throw std::runtime_error("Socket creation failed");
    }
	int status=setsockopt(socketFd, SOL_SOCKET,SO_REUSEADDR , &op, sizeof(op));
    memset(&serverAdresse, 0, sizeof(serverAdresse));
    serverAdresse.sin_family = AF_INET;
    serverAdresse.sin_port = htons(6667);
    serverAdresse.sin_addr.s_addr = inet_addr("127.0.0.1");
	bind(socketFd, (const struct sockaddr *)&serverAdresse, sizeof(serverAdresse));
	listen(socketFd, 20);
	int clientfd = accept(socketFd, NULL, NULL);
	char str[4090];
	recv(clientfd, str, 4090, 0);
	str[sizeof(str)] = '\0';
	std::cout << clientfd << " : " << str  << std::endl;
	while(1);
	// close(socketFd);
}
/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */