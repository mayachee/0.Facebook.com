#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <iostream>
# include <string>
# include <vector>
# include "User.hpp"

class Channel
{

	public:

				Channel();
				Channel(const std::string &name);
				Channel( Channel const & src );
				void addUser( User *user);
				void removeUser(const User *user);

				std::string getName() const;
				std::vector<User *> getUsers() const;

				~Channel();

				Channel &		operator=( Channel const & rhs );

				void	prodcastToChannel(std::string &message, User *client);

				void	prodcastToChannel(std::string &message);
				
			    int count_membres();
    			std::string get_topic();
			private:
				std::string _name;
				 std::string _topic; // new member variable for the topic
				std::vector<User *> _users;
		

};

std::ostream &			operator<<( std::ostream & o, Channel const & i );

#endif /* ********************************************************* CHANNEL_H */