/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:41:22 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/19 20:54:25 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./Commands.hpp"


void Server::kick(Client& sender, std::string buffer)
{
    std::string channel;
    std::string nickname;
    std::string reason;
    std::string::size_type pos;
    std::string::size_type pos2;
    std::string::size_type pos3;
    std::string::size_type pos4;
    
    pos = buffer.find(" ");
    if (pos == std::string::npos)
    {
        sender.send_reply(ERR_NEEDMOREPARAM
        return ;
    }
    channel = buffer.substr(0, pos);
    pos2 = buffer.find(" ", pos + 1);
    if (pos2 == std::string::npos)
    {
        sender.send_reply(ERR_NEEDMOREPARAM
        return ;
    }
    nickname = buffer.substr(pos + 1, pos2 - pos - 1);
    pos3 = buffer.find(" ", pos2 + 1);
    if (pos3 == std::string::npos)
    {
        sender.send_reply(ERR_NEEDMOREPARAM
        return ;
    }
    reason = buffer.substr(pos2 + 1, pos3 - pos2 - 1);
    pos4 = buffer.find(" ", pos3 + 1);
    if (pos4 != std::string::npos)
    {
        sender.send_reply(ERR_NEEDMOREPARAM
        return ;
    }
    if (channel[0] != '#' && channel[0] != '&')
    {
        sender.send_reply(ERR_NOSUCHCHANNEL, channel);
        return ;
    }
    if (nickname[0] != ':' && nickname[0] != '&')
    {
        sender.send_reply(ERR_NOSUCHNICK, nickname
        return ;
    }
    if (reason[0] != ':')
    {
        sender.send_reply(ERR_NEEDMOREPARAM
        return ;
    }
    if (this->_channels.find(channel) == this->_channels.end())
    {
        sender.send_reply(ERR_NOSUCHCHANNEL, channel);
        return ;
    }
    if (this->_channels[channel].find(sender.get_fd()) == this->_channels[channel].end())
    {
        sender.send_reply(ERR_NOTONCHANNEL, channel);
        return ;
    }
    if (this->_channels[channel].find(nickname) == this->_channels[channel].end())
    {
        sender.send_reply(ERR_USERNOTINCHANNEL, nickname, channel);
        return ;
    }

    for (std::map<int, User>::iterator it = this->_users.begin(); it != this->_users.end(); it++)
    {
        if (it->second.get_n)
            it->second.send_reply(ERR_USERNOTINCHANNEL, nickname, channel);
    }
        
}
    
