/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:40:44 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/19 20:41:51 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include ""

void Server::mode(Client& sender, std::string buffer)
{
// . i: Set/remove Invite-only channel ------- no arg 
// · t: Set/remove the restrictions of the TOPIC command to channel operators ------- no arg 
// · k: Set/remove the channel key (password) ------- 1 arg == key
// · o: Give/take channel operator privilege ---- 1 arg == user
// · l: Set/remove the user limit to channel ------- 1 arg == number

}
