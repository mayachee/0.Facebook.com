/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:41:20 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/19 20:55:02 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef COMMANDS_HPP
# define COMMANDS_HPP

#include "../tests/Server.hpp"



class Commands{
    
    public:
        void Server::kick(Client& sender, std::string buffer);
        
}
#endif