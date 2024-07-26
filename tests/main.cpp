/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayache- <mayache-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/24 22:57:00 by mayache-          #+#    #+#             */
/*   Updated: 2024/07/26 09:53:10 by mayache-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Channel.hpp"
#include "User.hpp"

// std::string joinChannel(string username, string nickname, const std::string& address, const std::string& IP, const std::string& channel)
// {
//     if (!nickname.empty())
//     {
//         return nickname + "@" + address + "." + IP + " JOIN " + channel;
//     }
//     else if (!username.empty())
//     {
//         return username + "@" + address + "." + IP + " JOIN " + channel;
//     }
// }

// int main()
// {
//     try
//     {
//         // Assuming user and server objects are available
//         // User user;
//         // // user.setUserName("mayache");
//         // user.setNickName("maya");

//         // std::string channel = "#general";
//         // std::cout << joinChannel(user.getUserName(), user.getNickName(), Server_name, IP, channel) << std::endl;
            
//         Server srv;
//         srv.setServerName("localhost");
//         srv.setIP("127.0.0.1");

//         // Add channels
//         srv.add_channel("#general");
//         srv.add_channel("#random");
//         srv.add_channel("#fuckyou");

//         // Print channels
//         std::cout << "Channels after adding:" << std::endl;
//         srv.print_channels();

//         // Find a channel
//         Channel* foundChannel = srv.find_channel("#random");
//         if (foundChannel != NULL) {
//             std::cout << "Found channel: " << foundChannel->get_name() << std::endl;
//         } else {
//             std::cout << "Channel not found." << std::endl;
//         }

//         // Remove a channel
//         srv.remove_channel("#random");

//         // Print channels
//         std::cout << "Channels after removing:" << std::endl;
//         srv.print_channels();


//          std::string nickname = "mayache-"; // replace with the nickname you want to find

//          std::cout << "ddddd" << std::endl;
//         User* user = srv.find_user(nickname);

//         if (user != nullptr) {
//             std::cout << "User found: " << user->getNickName() << std::endl;
//         } else {
//             std::cout << "User not found" << std::endl;
//         }
    
//         srv.start();

//     }
//     catch(const std::exception& e)
//     {
//         std::cerr << e.what() << '\n';
//     }
    
// }