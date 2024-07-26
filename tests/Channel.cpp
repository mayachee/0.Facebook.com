#include "Channel.hpp"

/*
** ------------------------------- CONSTRUCTOR --------------------------------
*/

Channel::Channel()
{
}

Channel::Channel(const std::string &name) : _name(name)
{

}

Channel::Channel( const Channel & src )
{
	*this = src;
}


/*
** -------------------------------- DESTRUCTOR --------------------------------
*/

Channel::~Channel()
{
}


/*
** --------------------------------- OVERLOAD ---------------------------------
*/

Channel &				Channel::operator=( Channel const & rhs )
{
	//if ( this != &rhs )
	//{
		//this->_value = rhs.getValue();
	//}
	return *this;
}

std::ostream &			operator<<( std::ostream & o, Channel const & i )
{
	//o << "Value = " << i.getValue();
	return o;
}


/*
** --------------------------------- METHODS ----------------------------------
*/

void Channel::addUser( User *user)
{
	_users.push_back(user);
}

void Channel::removeUser(const User *user)
{
	_users.erase(std::remove(_users.begin(), _users.end(), user), _users.end());
}

// int	Channel::countUsers()
// {
// 	return _users.size();
// }

// void	Channel::set_name(std::string str)
// {
// 	_name = str;
// }

/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */