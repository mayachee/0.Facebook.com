#ifndef SERVER_HPP
# define SERVER_HPP

# include <iostream>
# include <string>
# include <netinet/in.h>
# include <sys/socket.h>
# include <cstring>
# include <unistd.h>
# include <arpa/inet.h>
# include <netdb.h>

using std::string;
using std::cout;
using std::cerr;
using std::cin;
using std::endl;;



class Server
{

	public:

		Server();
		Server( Server const & src );
		~Server();
		void start();

		Server &		operator=( Server const & rhs );

	private:
		void _createserver();

};

std::ostream &			operator<<( std::ostream & o, Server const & i );

#endif /* ********************************************************** SERVER_H */