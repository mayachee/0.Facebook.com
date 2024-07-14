// #include "IRC.hpp"
#include "../include/IRC.hpp"

int main(int ac, char **av)
{
    if (ac != 3)
        std::cerr << "Error Missing Arguments" << std::endl;
    try
    {
        IRC irc;
        string port = av[1];
        string pass = av[2];
        irc.channel(port, pass);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}