#ifndef USER_HPP
# define USER_HPP

# include <iostream>
# include <string>


using std::string;
using std::cout;
using std::cerr;
using std::cin;
using std::endl;

class User
{

	public:

		User();
		User(int fd, const string &userName, const string &nickName);
		User( User const & src );
		~User();

		/// SETTERS AND GETTERS
		string getUserName() const;
		string getNickName() const;
		string getIpAdresse() const;
		bool getOperator() const;
		int getFd() const;

		int 		get_socket();

		// 
		void setFd(int &fd);
		void setUserName(const string &userName);
		void setNickName(const string &nickName);
		void setIpAdresse(const string &ipAdresse);
		void setOperator(bool op);

		User &		operator=( User const & rhs );

	private:
		int _fd;
		string _userName;
		string _nickName;
		std::string _ipAdresse;
    	bool _operators;
	

};

std::ostream &			operator<<( std::ostream & o, User const & i );

#endif /* ************************************************************ USER_H */