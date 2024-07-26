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

int	Server::send_msg(int dest_fd, std::string msg)
{
	// std::cout << dest_fd << " msg >> "<< msg;
	if (send(dest_fd, msg.c_str(), msg.size(), 0) == -1)
	{
		std::cout << "Send error to user [" << dest_fd << "]" << std::endl;
		return 1;
	}
	return 0;
}

void	Server::send_err(int code, User &sender, std::string arg1, std::string msg)
{
	std::stringstream s;

	s << ":" << Server_name << " " << code << " " << sender.getNickName() << " " << arg1 << " :" << msg << std::endl;

	send_msg(sender.get_socket(), s.str());
}

// void Server::print_channels() {
//     for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); ++it) {
//         std::cout << it->get_name() << std::endl;
//     }
// }

// Add a channel
// Channel* Server::add_channel(std::string name) {
//     Channel chan;
//     chan.set_name(name);
//     channels.push_back(chan);
//     return &channels.back();
// }

// // Remove a channel
// void Server::remove_channel(std::string name) {
//     for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); ++it) {
//         if (it->get_name() == name) {
//             channels.erase(it);
//             break;
//         }
//     }
// }

// Channel*	Server::find_channel(std::string name)
// {
// 	// std::cout << ">>> " << name << std::endl;
// 	int bl = 0;
// 	for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); it++)
// 	{
// 	it->set_name("#random");
// 		std::cout << "ddddd" << it->get_name() << std::endl;
// 		std::cout << "ddddd" << name << std::endl;
// 		if (it->get_name() == name)
// 		{
// 			bl = 1;
// 			std::cout << "ss" << std::endl;
// 			return (&(*it));
// 		}
// 	}
// 	// if (bl == 0)
// 	// {
// 	// 	return (NULL);
// 	// }
// }

// Find a channel
// Channel* Server::find_channel(std::string name) {
//     for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); ++it) {
//         if (it->get_name() == name) {
//             return &(*it);
//         }
//     }
//     return NULL; // return null if channel not found
// }

// Channel* Server::add_channel(std::string name)
// Add a channel
Channel* Server::add_channel(std::string name) {
    Channel chan;
    chan.set_name(name);
    _channels[name] = chan;
    return &_channels[name];
}

// Remove a channel
void Server::remove_channel(std::string name) {
    _channels.erase(name);
}

// Find a channel
Channel* Server::find_channel(std::string name) {
    std::map<std::string, Channel>::iterator it = _channels.find(name);
    if (it != _channels.end()) {
        return &(it->second);
    }
    return NULL; // return null if channel not found
}

// Print all channels
void Server::print_channels() {
    for (std::map<std::string, Channel>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
        std::cout << it->first << std::endl;
    }
}

User*	Server::find_user(std::string name)
{
	User *user;
	// __map_node_handle
	// user->getUserName();
	std::cout << user->getUserName() << std::endl;
for (std::map<int, User*>::iterator it = _users.begin(); it != _users.end(); ++it)
{
    if (it->second->getNickName() == name)
    {
		std::cout << it->second->getNickName() << std::endl;
        return it->second;
    }
}
	return (NULL);
}

void 	Server::kick(User &sender, std::string buffer)
{
	(void)sender;
	(void)buffer;
	std::cout << "KICK" << std::endl;
	std::cout << buffer << std::endl;

	std::istringstream input(buffer);
	std::stringstream s;
	std::string name_channel;
	getline(input, name_channel, ' ');

	std::string target;
	getline(input, target, ' ');


	if(name_channel.empty() || target.empty())
	{
		send_err(461, sender, "KICK", "Not enough parameters"); //return("ERR_NEEDMOREPARAMS");
		return ;
	}

	std::string reason;
	getline(input, reason, ' ');

	// std::cout << "ddd" << input << std::endl;

	// if (name_channel.at(0) != '#')
	// {
	// 	send_err(403, sender, name_channel, "No such channel");
	// 	return ;
	// }
	// else
	// 	name_channel.erase(name_channel.begin()); // delete first charcater  ( # )

	std::cout << name_channel << std::endl;
	std::cout << sender << std::endl;
	Channel* chan = find_channel("#general"); 
	if (chan == NULL)
	{
		send_err(403, sender, "#general", "No such channel");
	}
	else
	if (chan != NULL)
	{
		std::cout << "dd" << target << std::endl;
		// User* baduser = find_client(target);
		// if (baduser == NULL)
		// {
		// 	send_err(401, sender, target, "No such nick/channel");
		// 	return ;
		// }

		// case remove user from channel
		// chan->removeUser(*baduser);
		// if (chan->countUsers() == 0)
		// {
		// 	remove_channel(*chan);
		// }

		// send_msg(sender.get_socket(), s.str());
	}

	std::cout << "end kick" << std::endl;
	// std::string nickname = sender.getNickName();
	// std::string username = sender.getUserName();
        // example: 
	 // :WiZ!jto@tolsun.oulu.fi KICK #Finnish John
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
    std::string joinMsg = ":"  "@localhost." + IP +" JOIN " + channelName + "\r\n";
    send(user->getFd(), joinMsg.c_str(), joinMsg.length(), 0);

	// nickname!username@address.IP JOIN #general

	}


	// if (command == "kick")
	// {
		std::string namekicker = "John";
		std::string kickmssg = ":"  "mayache- KICK " + channelName + " " + namekicker + "\r\n";
		kick(*user, kickmssg);
		 // :WiZ!jto@tolsun.oulu.fi KICK #Finnish John
	// }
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