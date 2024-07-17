#include "Channel.hpp"

/*
** ------------------------------- CONSTRUCTOR --------------------------------
*/

Channel::Channel()
{
}

Channel::Channel(string &name) : _name(name);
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
	if ( this != &rhs )
	{
		this->_name = rhs._name;
	}
	return *this;
}

std::ostream &			operator<<( std::ostream & o, Channel const & i )
{
	//o << "Value = " << i.getValue();
	return o;
}


/*
** --------------------------------- METHODS ----------------------------------
/*
** --------------------------------- GETTERES ----------------------------------
*/

string Channel::getName() const
{
	return this->_name;
}
string Channel::getTopic() const
{
	return this->_topic;
}

size_t Channel::getUsers() const
{
	return this->_users;
}

size_t Channel::getLimit() const
{
	return this->_limit;
}

/*
** --------------------------------- SETTERS ---------------------------------
*/

void Channel::setName(string &name)
{
	this->_name = name;
}

void Channel::setTopic(string &topic)
{
	this->_topic = topic;
}

void Channel::setUsers(size_t users)
{
	this->_users = users;
}

void Channel::setLimit(size_t limit)
{
	this->_limit = limit;
}

void Channel::setPassword(string &password)
{
	this->_password = password;
}
/*
** --------------------------------- ACCESSOR ---------------------------------
*/



/* ************************************************************************** */