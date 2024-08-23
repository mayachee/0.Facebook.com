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

void Server::printChannels() const
{
    if (_channels.empty())
    {
        std::cout << "No channels exist." << std::endl;
        return;
    }

    std::cout << "Existing channels:" << std::endl;
    for (std::map<std::string, Channel>::const_iterator it = _channels.begin(); it != _channels.end(); ++it) {
        const std::string& channelName = it->first;
        const Channel& channel = it->second;
        
        std::cout << "- " << channelName << " (";
        
        const std::vector<User*>& users = _channels.find(channelName)->second.getUsers();
        std::cout << users.size() << " user";
        if (users.size() != 1) std::cout << "s";
        std::cout << "): ";
        
        for (std::vector<User*>::size_type i = 0; i < users.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << users[i]->getNickName();
        }
        std::cout << std::endl;
    }
}

void	Server::start(string port, string password)
{
	std::cout << "Server started" << std::endl;
	_password = password;
	_createServer(port);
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
	try
	{
		 User* newUser = new User(clientfd, "random" + std::to_string(clientfd), "random");
        _users[clientfd] = newUser;
			_setNonBlocking(clientfd);
		FD_SET(clientfd, &_masterSet);
		_clients.push_back(clientfd);
		_authenticated[clientfd] = true;
	if (clientfd > _maxFd) 
		_maxFd = clientfd;
	cout << "New connection for the socket :" << clientfd << endl;
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
}

void	Server::_brodcastMessage(string ChannelName, string message)
{
	map<string, Channel>::iterator it = _channels.find(ChannelName);

	if (it != _channels.end())
	{
		Channel &channel = it->second;
		vector<User *> users = channel.getUsers();
		for (size_t i = 0; i < users.size(); i++)
		{
			User *user = users[i];
			send(user->getFd(), message.c_str(), message.size(), 0);
		}
	}
	
}

// void Server::_findChannel(map<string, Channel> channels)
// {
// 	if (channels) 
// }

void Server::_hundleMessage(string message, int clientFd)
{
	std::istringstream iss(message);
	string command;
	User *user;
	user = _users[clientFd];;
	while (iss >> command)
	{
		if (command == "PASS")
			{
				string password;
				iss >> password;
				if (password != _password)
				{
					string response = "The password is incorrect \n";
					send(clientFd, response.c_str(), response.size(), 0);
					break ;
				}
			}
		else if (command == "NICK")
		{
			string nickName;
			iss >> nickName;
			string msgNick = ":" + user->getNickName() + "!" + user->getUserName() + "@" + "0.0.0.0.IP NICK :" + nickName + "\r\n";
			user->setNickName(nickName);
			send(clientFd, msgNick.c_str(), msgNick.size(), 0);
		}
		else if (command == "USER")
		{
			string userName, realName, ipAdresse;
			iss	>> userName;
			user->setUserName(userName);
			iss >> realName;
			iss >> ipAdresse;
			user->setIpAdresse(ipAdresse);
		}
		else if (command == "JOIN")
		{
			string channelName;
			iss >> channelName;
			_channels[channelName] = Channel(channelName);
			bool op = (_channels.find(channelName) == _channels.end());

			Channel& channel = _channels[channelName];
			if (channel.isInviteOnly())
			{
				string response = "invite only";
				send(clientFd, response.c_str(), response.size(), 0);
			}
			if (channel.getUserLimit())
			{
				if (channel.count_membres() >= channel.getUserLimit())
				{
					string response = "Channel is full";
					send(clientFd, response.c_str(), response.size(), 0);
				}
			}
			// if (channel.getKey())
			// {
			// 	string key;
			// 	iss >> key;
			// 	if (key != channel.getKey())
			// 	{
			// 		string response = "Wrong key";
			// 		send(clientFd, response.c_str(), response.size(), 0);
			// 	}
			// }

			channel.addUser(user);
			string joinMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP JOIN " + channelName + " * :realname\r\n";
			send(clientFd, joinMsg.c_str(), joinMsg.size(), 0);
		}
		else if (command == "PRIVMSG")
		{
			string recipent;
			iss >> recipent;
			if (recipent[0] == '#')
			{
				if (_channels.find(recipent) != _channels.end())
				{
					string msg;
					iss >> msg;
					Channel &channel = _channels[recipent];
					vector<User *> users = channel.getUsers();

					for (vector<User *>::iterator it = users.begin();  it != users.end(); it++)
					{
						User *user = *it;
						string message = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP PRIVMSG " + recipent + " " + msg.substr(1) + "\r\n";
						send(user->getFd(), message.c_str(), message.size(), 0);
					}
				}
			}
			else
			{

				map<int , User *>::iterator it = _users.begin();
				while (it != _users.end())
				{
					User *use = it->second;
					if(use->getNickName() == recipent)
					{
						string message;
						iss >> message;
						string prvMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP PRIVMSG " + recipent + " " +  message + "\r\n";
						send(use->getFd(), prvMsg.c_str(), prvMsg.size(), 0);
					}
					++it;
				}
			}
		}
		else if (command == "WHO")
		{
			string channelName;
			iss >> channelName;

			if (_channels.find(channelName) != _channels.end())
			{
				Channel &channel = _channels[channelName];
				vector<User *> users = channel.getUsers();
				string msg = ":127.0.0.1 353 " + user->getNickName() + " = " + channelName + " :";
				for(vector<User *>::iterator it = users.begin() ; it != users.end() ; ++it)
				{
					User *use = *it;
					msg = msg + use->getNickName() + " ";
				}
				msg = msg + "\r\n";
				send(user->getFd(), msg.c_str(), msg.size(), 0);
				for(vector<User *>::iterator it = users.begin() ; it != users.end() ; ++it)
				{
					User *use = *it;
					string sendNickName = ":127.0.0.1 354 " + user->getNickName() + " 152 " + channelName + " " + use->getNickName() + " " + use->getIpAdresse() + ".IP * .127.0.0.1";

				}
				string endList;
				endList = ":127.0.0.1 315 " + user->getNickName() + " " + channelName + " :End of /WHO list.\r\n";
				send(user->getFd(), endList.c_str(), endList.size(), 0);
			}
		}
		else if (command == "KICK")
		{
			string channelName, nickName;
			iss >> channelName;
			iss >> nickName;
			if (_channels.find(channelName) != _channels.end())
			{
				Channel &channel = _channels[channelName];
				vector<User *> users = channel.getUsers();
				for(vector<User *>::iterator it = users.begin() ; it != users.end() ; ++it)
				{
					User *use = *it;
					if (use->getNickName() == nickName)
					{
						string kickMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP KICK " + channelName + " " + nickName + " :Kicked by " + user->getNickName() + "\r\n";
						send(use->getFd(), kickMsg.c_str(), kickMsg.size(), 0);
						channel.removeUser(use);
					}
				}
			}
		}
		else if (command == "QUIT")
		{
			string msg;
			iss >> msg;
			string quitMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP QUIT :" + msg + "\r\n";
			send(user->getFd(), quitMsg.c_str(), quitMsg.size(), 0);
			close(user->getFd());
			FD_CLR(user->getFd(), &_masterSet);
			_clients.erase(std::remove(_clients.begin(),_clients.end(), user->getFd()), _clients.end());
			_authenticated.erase(user->getFd());
		}
		else if (command == "PART")
		{
			string channelName;
			iss >> channelName;
			if (_channels.find(channelName) != _channels.end())
			{
				Channel &channel = _channels[channelName];
				vector<User *> users = channel.getUsers();
				for(vector<User *>::iterator it = users.begin() ; it != users.end() ; ++it)
				{
					User *use = *it;
					if (use->getNickName() == user->getNickName())
					{
						string partMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP PART " + channelName + " :Leaving channel\r\n";
					}
				}
			}
		}
		else if (command == "OPER")
		{
			string userName, password;
			iss >> userName;
			iss >> password;
			if (userName == "admin" && password == "admin")
			{
				user->setOperator(true);
				string operMsg = ": " + user->getNickName() + "!" + user->getUserName() + "@" +
				user->getIpAdresse() + ".IP MODE " + user->getNickName() + " +o\r\n";
				send(user->getFd(), operMsg.c_str(), operMsg.size(), 0);
			}
		}
		else if (command == "LIST")
		{
			list(*user);
		}
		else if (command == "TOPIC")
		{
			string channelName;
			iss >> channelName;
			if (_channels.find(channelName) != _channels.end())
			{
				Channel &channel = _channels[channelName];
				if (channel.isTopicRestricted() && !channel.isOperator(user->getNickName()))
				{
					string response = "403 " + user->getNickName() + " :You're not an operator of this channel.\r\n";
					send(user->getFd(), response.c_str(), response.size(), 0);
				}
				else {
					string newTopic;
					iss >> newTopic;
					channel.setTopic(newTopic);

					string topicMsg = ":" + user->getNickName() + "!" + user->getUserName() + "@" + user->getIpAdresse() + ".IP TOPIC " + channelName + " :" + newTopic + "\r\n";
				}
			}
		}
		else if (command == "MODE")
		{
    string target;
    string mode;
    iss >> target >> mode;
	std::cout << mode << std::endl;

    if (_channels.find(target) != _channels.end()) // target is a channel
    {
		std::cout << "ffff" << target << std::endl;

        Channel &channel = _channels[target];
        if (mode[0] == '+') // adding a mode
        {
            if (mode[1] == 'l') // setting a user limit
            {
                int limit;
                iss >> limit;
                channel.setUserLimit(limit);
            }
	        else if (mode[1] == 'i') // setting a channel to invite-only
			{
				channel.setInviteOnly();
			}
			else if (mode[1] == 't') // restricting TOPIC command to operators
			{
				channel.restrictTopic();
			}
			else  if (mode[1] == 'k') // setting a channel key
			{
				std::string newKey;
				iss >> newKey;
				channel.setKey(newKey);
			}
		    else if (mode[1] == 'o') // giving a user operator privileges
			{
				std::string user;
				iss >> user;
				channel.addOperator(user);
			}
            else
            {
                channel.addMode(mode.substr(1));
            }
        }
        else if (mode[0] == '-') // removing a mode
        {
            if (mode[1] == 'l') // removing a user limit
            {
                channel.removeUserLimit();
            }
		    else if (mode[1] == 'i') // removing invite-only status from a channel
			{
				channel.removeInviteOnly();
			}
			else if (mode[1] == 't') // removing restriction on TOPIC command
			{
				channel.removeTopicRestriction();
			}
			else if (mode[1] == 'k') // removing a channel key
			{
				channel.removeKey();
			}
			else if (mode[1] == 'o') // taking away a user's operator privileges
			{
				std::string user;
				iss >> user;
				channel.removeOperator(user);
			}		
            else
            {
                channel.removeMode(mode.substr(1));
            }
        }
    }
    // ... existing code ...
		}

}
 }

 void Server::list(User& user)
{
    send_reply(321, user, "Channel", "Users Name");

    for (map<string, Channel>::iterator it = _channels.begin(); it != _channels.end(); it++)
    {
        std::stringstream ss;
        ss << "#" << it->first << " " << it->second.count_membres();
        send_reply(322, user, ss.str(), it->second.get_topic());
    }

    send_reply(323, user, "", "End of /LIST");
}

void Server::send_reply(int code, User& client, const std::string& arg1, const std::string& arg2)
{
     std::stringstream ss;
    ss << ":" << code << " " << arg1 << " " << arg2 << "\r\n";
    std::string msg = ss.str();

    // Assuming Client has a method getFd() that returns a file descriptor
    int fd = client.getFd();

    // Send the message to the client
    send(fd, msg.c_str(), msg.size(), 0);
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
		// cout MM /
		_hundleMessage(str, ClientFd);
	}
}

void Server::_createServer(string port)
{
    int socketFd;
    struct sockaddr_in serverAdresse;
	int op = 1;
    socketFd = socket(PF_INET, SOCK_STREAM, 0);
    if (socketFd < 0) {
        throw std::runtime_error("Socket creation failed");
    }
	int status = setsockopt(socketFd, SOL_SOCKET,SO_REUSEADDR , &op, sizeof(op));
    memset(&serverAdresse, 0, sizeof(serverAdresse));
    serverAdresse.sin_family = AF_INET;
    serverAdresse.sin_port = htons(strtod(port.c_str(), NULL));
    serverAdresse.sin_addr.s_addr = inet_addr("127.0.0.1");
	bind(socketFd, (const struct sockaddr *)&serverAdresse, sizeof(serverAdresse));
	listen(socketFd, 20);
	_setNonBlocking(socketFd);
	FD_ZERO(&_masterSet);
	FD_SET(socketFd, &_masterSet);
	_maxFd = socketFd;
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
				_hundleClientMessage(clientFd);
		}
	// printChannels();
	}
	close(socketFd);
}
/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */