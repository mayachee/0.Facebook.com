#include "IRC.hpp"

/*
** ------------------------------- CONSTRUCTOR --------------------------------
*/

IRC::IRC()
{
}

IRC::IRC( const IRC & src )
{
}


/*
** -------------------------------- DESTRUCTOR --------------------------------
*/

IRC::~IRC()
{
}


/*
** --------------------------------- OVERLOAD ---------------------------------
*/

IRC &				IRC::operator=( IRC const & rhs )
{
	//if ( this != &rhs )
	//{
		//this->_value = rhs.getValue();
	//}
	return *this;
}

std::ostream &			operator<<( std::ostream & o, IRC const & i )
{
	//o << "Value = " << i.getValue();
	return o;
}


/*
** --------------------------------- METHODS ----------------------------------
*/

void IRC::channel(string &port, string &pass)
{
	
}

/*
** --------------------------------- ACCESSOR ---------------------------------
*/


/* ************************************************************************** */