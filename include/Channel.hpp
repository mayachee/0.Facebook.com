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

		// getters 
		string getName() const;
		string getTopic() const;
		string getPassword() const;
		size_t getUsers() const;
		size_t getLimit() const;

		// setters
		void setName(string &name);
		void setTopic(string &topic);
		void setPassword(string &password);
		void setUsers(size_t users);
		void setLimit(size_t limit);
		

	private:
		string _name;
		string _topic;
		size_t _users;
		size_t _limit;
		string _password;
};

std::ostream &			operator<<( std::ostream & o, Channel const & i );

#endif /* ********************************************************* CHANNEL_H */