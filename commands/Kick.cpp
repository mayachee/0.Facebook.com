/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:41:22 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/20 09:42:08 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../tests/Server.hpp"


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
        sender.send_reply(0);
        return ;
    }
    // channel = buffer.substr(0, pos);
    // pos2 = buffer.find(" ", pos + 1);
    // if (pos2 == std::string::npos)
    // {
    //     sender.send_reply(ERR_NEEDMOREPARAM);
    //     return ;
    // }
    // nickname = buffer.substr(pos + 1, pos2 - pos - 1);
    // pos3 = buffer.find(" ", pos2 + 1);
    // if (pos3 == std::string::npos)
    // {
    //     sender.send_reply(ERR_NEEDMOREPARAM);
    //     return ;
    // }
        
}
    
