#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <iostream>
# include <string>

using std::string;
class Channel
{

	public:

		Channel();
		Channel(string &name);
		Channel( Channel const & src );
		~Channel();

		Channel &		operator=( Channel const & rhs );

	private:
		string _name;

};

std::ostream &			operator<<( std::ostream & o, Channel const & i );

#endif /* ********************************************************* CHANNEL_H */