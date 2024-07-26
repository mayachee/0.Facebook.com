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
				
				~Channel();

				Channel &		operator=( Channel const & rhs );

			    // std::string get_name() const {
				// 	return _name;
				// }
				// void		set_name(std::string str);

				void set_name(std::string n) { _name = n; }
    			std::string get_name() const { return _name; }

				// added by mayache 
				// int			countUsers();
			private:
				std::string _name;
				std::vector<User *> _users;
		

};

std::ostream &			operator<<( std::ostream & o, Channel const & i );

#endif /* ********************************************************* CHANNEL_H */