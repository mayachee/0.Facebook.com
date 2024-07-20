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
	_createServer();
}


// void Server::_authentification(int socketFd, const string &nickName, const string &userName)
// {
//     if (_users.find(socketFd) == _users.end()) {
//         User* newUser = new User(socketFd, userName, nickName);
//         _users[socketFd] = newUser;
//         std::string response = ":" + nickName + "!~" + userName + "@localhost + NICK " + nickName + "\r\n";
//         response += "localhost 001 " + nickName + " Welcome to 0.Facebook\r\n";
//         send(socketFd, response.c_str(), response.length(), 0);
//     }
// }

void Server::_setNonBlocking(int socketFd)
{
	int flags = fcntl(socketFd, F_GETFL, 0);
	if (flags == -1) 
	{
		throw std::runtime_error("Failed to get socket flags");
	}
	flags |=  O_NONBLOCK;
	if (fcntl(socketFd, F_SETFL, flags) == -1) 
	{
		throw std::runtime_error("Failed to set socket to non-blocking");
	}

}

void Server::_hundleNewConnection(int socketFd)
{
	int clientfd = accept(socketFd, NULL, NULL);
	if (clientfd < 0)
	{
		throw std::runtime_error("Accept failed");
		return ;
	}
	_setNonBlocking(clientfd);
	FD_SET(clientfd, &_masterSet);
	_clients.push_back(clientfd);
	_authenticated[clientfd] = true;
	if (clientfd > _maxFd)
		_maxFd = clientfd;
	cout << "New connection for the socket :" << clientfd << endl;
}

void Server::_hundleMessage(string message, int clientFd)
{
	std::istringstream iss(message);
	string channelName = "#general";
	User *user;
	user = _users[clientFd];

	string command;
	iss >> command;
	if (command == "join" || command == "JOIN")
	{
		_channels[channelName] = Channel(channelName);
		Channel& channel = _channels[channelName];

    // Add the user to the channel
    channel.addUser(user);
    // Send join confirmation to the user
    std::string joinMsg = ":"  "@localhost JOIN " + channelName + "\r\n";
    send(user->getFd(), joinMsg.c_str(), joinMsg.length(), 0);

	// nickname!username@address.IP JOIN #general

	}
}

void Server::_hundleClientMessage(int ClientFd)
{
	char str[4090];
	int bytesReceived = recv(ClientFd, str, 4090, 0);
	if (bytesReceived <= 0)
	{
		if (bytesReceived == 0)
			std::cout << "Connection closed" << std::endl;
		else
			std::cerr << "Failed to receive message" << std::endl;
		close(ClientFd);
		FD_CLR(ClientFd, &_masterSet);
		_clients.erase(std::remove(_clients.begin(),_clients.end(), ClientFd), _clients.end());
		_authenticated.erase(ClientFd);
	}
	else
	{

		str[bytesReceived] = '\0';
		// _authentification(ClientFd, )
		_hundleMessage(str, ClientFd);
		std::cout << "Received: " << str << std::endl;
		if (send(ClientFd, str, bytesReceived, 0) == -1)
		{
			std::cerr << "Failed to send message" << std::endl;
		}
	}
	// _authentification()
}

void Server::_createServer()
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
	_setNonBlocking(socketFd);
	FD_ZERO(&_masterSet);
	FD_SET(socketFd, &_masterSet);
	_maxFd = socketFd;
	cout << "Server started" << endl;
	while (1)
	{
		_readSet = _masterSet;
		int activity = select(_maxFd + 1, &_readSet, NULL, NULL, NULL);
		if (activity < 0)
			throw std::runtime_error("Select failed");
		if (FD_ISSET(socketFd, &_readSet))
			_hundleNewConnection(socketFd);
		for (int i = 0; i < _clients.size(); i++)
		{
			int clientFd = _clients[i];
			if (FD_ISSET(clientFd, &_readSet))
			{
				_hundleClientMessage(clientFd);
			}
		}
	}
	close(socketFd);
}
/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */