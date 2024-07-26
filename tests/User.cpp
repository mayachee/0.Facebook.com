#include "User.hpp"

/*
** ------------------------------- CONSTRUCTOR --------------------------------
*/

User::User()
{
}

User::User(int fd, const string &userName, const string &nickName) : _fd(fd), _userName(userName), _nickName(nickName)
{
}

User::User( const User & src )
{
}


/*
** -------------------------------- DESTRUCTOR --------------------------------
*/

User::~User()
{
}


/*
** --------------------------------- OVERLOAD ---------------------------------
*/

User &				User::operator=( User const & rhs )
{
	if ( this != &rhs )
	{
		this->_fd = rhs.getFd();
		this->_nickName = rhs.getNickName();
		this->_userName = rhs.getUserName();
	}
	return *this;
}

std::ostream &			operator<<( std::ostream & o, User const & i )
{
	//o << "Value = " << i.getValue();
	return o;
}


/*
** --------------------------------- METHODS ----------------------------------
*/

int User::getFd() const
{
	return _fd;
}

string User::getUserName() const
{
	return _userName;
}

string User::getNickName() const
{
	return _nickName;
}

void User::setFd(int &fd)
{
	_fd = fd;
}

void User::setUserName(const string &userName)
{
	_userName = userName;
}

void User::setNickName(const string &nickName)
{
	_nickName = nickName;
}


// added by me
int 		User::get_socket()
{
	return (_fd);
}

/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */