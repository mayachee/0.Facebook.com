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

		Server();
		Server( Server const & src );
		~Server();
		void start(string port, string password);
		// void	send_err(int code, User &sender, std::string arg1, std::string msg);

		Server &		operator=( Server const & rhs );
		void list(User& user);

		void send_reply(int code, User& client, const std::string& arg1, const std::string& arg2);
	private:
		fd_set _masterSet;
		fd_set _readSet;
		map<int, User *> _users;
		map<int, bool> _authenticated;
		map<string, Channel> _channels;
		vector<int> _clients;
		int _maxFd;
		string _password;
		
		void _createServer(string port);
		void _setNonBlocking(int socketFd);
		void _hundleNewConnection(int socketFd);
		void _hundleClientMessage(int ClientFd);
		void _hundleMessage(string message, int clientFd);
		void _sendMessage();
		void _brodcastMessage(string ChannelName, string message);
		void _findChannel();

		void printChannels() const ;
};

std::ostream &			operator<<( std::ostream & o, Server const & i );

#endif /* ********************************************************** SERVER_H */