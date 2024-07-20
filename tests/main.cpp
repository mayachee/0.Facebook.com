#include "Server.hpp"
#include "Channel.hpp"
#include "User.hpp"

std::string joinChannel(string username, string nickname, const std::string& address, const std::string& IP, const std::string& channel)
{
    if (!nickname.empty())
    {
        return nickname + "@" + address + "." + IP + " JOIN " + channel;
    }
    else if (!username.empty())
    {
        return username + "@" + address + "." + IP + " JOIN " + channel;
    }
}

int main()
{
    try
    {
        // Assuming user and server objects are available
        User user;
        // user.setUserName("mayache");
        user.setNickName("maya");

        std::string address = "localhost";
        std::string IP = "127.0.0.1";
        std::string channel = "#general";
        std::cout << joinChannel(user.getUserName(), user.getNickName(), address, IP, channel) << std::endl;
            
        Server srv;
        srv.start();


    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}