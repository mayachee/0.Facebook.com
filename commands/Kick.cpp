/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:41:22 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/26 09:36:33 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../tests/Server.hpp"

void	Server::send_err(int code, User &sender, std::string msg)
{
	std::stringstream s;

	s << ":" << servername << " " << code << " " << sender.get_nickname() << " :" << msg << std::endl;

	send_msg(sender.get_socket(), s.str());
}

void	Server::send_err(int code, User &sender, std::string arg1, std::string msg)
{
	std::stringstream s;

	s << ":" << servername << " " << code << " " << sender.get_nickname() << " " << arg1 << " :" << msg << std::endl;

	send_msg(sender.get_socket(), s.str());
}

Channel*	Server::find_channel(std::string name)
{
	for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); it++)
	{
		if (it->get_name() == name)
		{
			return (&(*it));
		}
	}
	return (NULL);
}

User *	Server::find_user(int socket)
{
	for (std::vector<User
	 >::iterator it = users.begin(); it != users.end(); it++)
	{
		if (it->get_socket() == socket)
		{
			return (&(*it));
		}
	}
	return (NULL);
}

User *	Server::find_user(std::string name)
{
	// check if anyone has the same username
	for (std::vector<User
	 >::iterator it = users.begin(); it != users.end(); it++)
	{
		if (it->get_nickname() == name)
		{
			return (&(*it));
		}
	}
	return (NULL);
}


void	Server::remove_user(User &user)
{

	// std::cout << "-----rm-----" << std::endl;

	int sock = user.get_socket();
	for (std::vector<User
	 >::iterator it = users.begin(); it != users.end(); it++)
	{
		if (it->get_socket() == sock)
		{
			users.erase(it);
			break ;
		}
	}
	pool.remove_from_poll(sock);
}


void Channel::remove_membre(User & user)
{
	for (std::vector<User>::iterator it = members.begin(); it != members.end(); it++)
	{
		if (it->get_nickname() == user.get_nickname())
		{
			members.erase(it);
			break ;
		}
	}
}


int	Channel::count_membres()
{
	return members.size();
}

void	Server::remove_channel(Channel &chan)
{
	for (std::vector<Channel>::iterator it = channels.begin(); it != channels.end(); it++)
	{
		if (it->get_name() == chan.get_name())
		{
			channels.erase(it);
			break ;
		}
	}
}


std::string	Server::create_tag(User & user)
{
	std::stringstream s;

	s << user.get_nickname() << "!" << user.get_username() << "@" << user.get_address() << ".IP";

	return s.str();
}

int	Server::send_msg(int dest_fd, std::string msg)
{
	// std::cout << dest_fd << " msg >> "<< msg;
	if (send(dest_fd, msg.c_str(), msg.size(), 0) == -1)
	{
		std::cout << "Send error to user [" << dest_fd << "]" << std::endl;
		return 1;
	}
	return 0;
}

Client*	Server::find_client(std::string name)
{
	// check if anyone has the same username
	for (std::vector<Client>::iterator it = clients.begin(); it != clients.end(); it++)
	{
		if (it->get_nickname() == name)
		{
			return (&(*it));
		}
	}
	return (NULL);
}


void 	Server::kick(User &sender, std::string buffer)
{
	std::istringstream input(buffer);
	std::stringstream s;
	std::string name_channel;
	getline(input, name_channel, ' ');

	std::string target;
	getline(input, target, ' ');

	if(name_channel.empty() || target.empty())
	{
		send_err(461, sender, "KICK", "Not enough parameters"); //return("ERR_NEEDMOREPARAMS");
		return ;
	}

	std::string reason;
	getline(input, reason, ' ');

	if (name_channel.at(0) != '#')
	{
		send_err(403, sender, name_channel, "No such channel");
		return ;
	}
	else
		name_channel.erase(name_channel.begin()); // delete first charcater  ( # )

	Channel* chan = find_channel(name_channel); 
	if (chan == NULL)
	{
		send_err(403, sender, name_channel, "No such channel");
	}
	else if (chan != NULL)
	{
		User* baduser = find_client(target);
		if (baduser == NULL)
		{
			send_err(401, sender, target, "No such nick/channel");
			return ;
		}
		// if (!chan->is_membre_mode(sender, 'o'))
		// {
		// 	send_err(482, sender, sender.get_nickname(), "You're not channel operator");
		// 	return ;
		// }

		chan->remove_membre(*baduser);
		if (chan->count_membres() == 0)
			remove_channel(*chan);

		s << ":" << create_tag(sender) << " KICK #" << chan->get_name() << " " << baduser->get_nickname();
		if(reason.size() > 1 && reason.front() == ':')
			s << " :" << buffer.substr(buffer.find(":") + 1, buffer.length() - 1 - buffer.find(":"));
		s << std::endl ;

		send_msg(baduser->get_socket(), s.str());

	}
	else if (name_channel == "local")
	{
		User
	 * baduser = find_client(target);
		if (baduser == NULL)
		{
			send_err(401, sender, target, "No such nick/channel");
			return ;
		}
		// if (!sender.is_mode('o'))
		// {
		// 	send_err(482, sender, sender.get_nickname(), "You're not operator");
		// 	return ;
		// }

		s << ":" << create_tag(sender) << " KICK : you have been kicked" << std::endl ;
		if(reason.size() > 1 && reason.front() == ':')
			s << " :" << buffer.substr(buffer.find(":") + 1, buffer.length() - 1 - buffer.find(":"));
		s << std::endl ;
		send_msg(baduser->get_socket(), s.str());

		remove_client(*baduser);
	}
    
        // example: 
	 // :WiZ!jto@tolsun.oulu.fi KICK #Finnish John
}

