#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <iostream>
# include <string>
# include <vector>
# include "User.hpp"
#include <set>
# include <map>  // Add this line

class Channel
{
	int userLimit;
	bool invite_only;
	bool topic_restricted;
	std::string key;
	std::set<std::string> voice_users;
	std::set<std::string> operators;
	std::map<std::string, bool> modes;
	
	public:

	    void setInviteOnly() {
			invite_only = true;
		}

		void removeInviteOnly() {
			invite_only = false;
		}

		bool isInviteOnly() const {
			return invite_only;
		}

		void restrictTopic() {
			topic_restricted = true;
		}

		void removeTopicRestriction() {
			topic_restricted = false;
		}

		bool isTopicRestricted() const {
			return topic_restricted;
		}

		void setKey(const std::string& newKey) {
			key = newKey;
		}

		void removeKey() {
			key.clear();
		}

		const std::string& getKey() const {
			return key;
		}

		void giveVoice(const std::string& user) {
			voice_users.insert(user);
		}

		void removeVoice(const std::string& user) {
			voice_users.erase(user);
		}

		bool hasVoice(const std::string& user) const {
			return voice_users.find(user) != voice_users.end();
		}

		void addOperator(const std::string& user) {
			operators.insert(user);
		}

		void removeOperator(const std::string& user) {
			operators.erase(user);
		}

		bool isOperator(const std::string& user) const {
			return operators.find(user) != operators.end();
		}

		void addMode(std::string mode) { modes[mode] = true; }  // Add this method
    	void removeMode(std::string mode) { modes.erase(mode); }  // Add this method

		void setUserLimit(int limit) { userLimit = limit; }  // Add this method
		void removeUserLimit() { userLimit = -1; }  // Add this method
		int getUserLimit() { return userLimit; }  // Add this method
				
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