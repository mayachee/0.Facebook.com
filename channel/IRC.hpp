#ifndef IRC_HPP
# define IRC_HPP

# include <iostream>
# include <string>

class IRC
{

	public:

		IRC();
		IRC( IRC const & src );
		~IRC();

		IRC &		operator=( IRC const & rhs );

	private:

};

std::ostream &			operator<<( std::ostream & o, IRC const & i );

#endif /* ************************************************************* IRC_H */