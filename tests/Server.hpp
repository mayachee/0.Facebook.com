#ifndef SERVER_HPP
# define SERVER_HPP

// class

# include "User.hpp"
# include "Channel.hpp"

# include <iostream>
# include <string>
# include <netinet/in.h>
# include <sys/socket.h>
# include <cstring>
# include <unistd.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <map>
# include <fcntl.h>
# include <vector>
# include <sstream>


using std::string;
using std::cout;
using std::cerr;
using std::cin;
using std::endl;
using std::map;
using std::vector;


class Server
{

	public:
		// added by mayache //
		std::vector<Client>		clients;
		std::vector<Channel>	channels;

		Server();
		Server( Server const & src );
		~Server();
		void start();

		Server &		operator=( Server const & rhs );
		// mayache added // Commands 
		// void kick(User &sender, std::string buffer);
		// void	join(User &sender, std::string buffer);
	
	private:
		fd_set _masterSet;
		fd_set _readSet;
		map<int, User *> _users;
		map<int, bool> _authenticated;
		// std::map<int, User*> _users;
		map<string, Channel> _channels;
		vector<int> _clients;
		int _maxFd;

		void _createServer();
		void _setNonBlocking(int socketFd);
		void _hundleNewConnection(int socketFd);
		void _hundleClientMessage(int ClientFd);
		void _hundleMessage(string message, int clientFd);
		// void _authentification(int socketFd, const string &nickName, const string &userName);


};

std::ostream &			operator<<( std::ostream & o, Server const & i );

#endif /* ********************************************************** SERVER_H */
