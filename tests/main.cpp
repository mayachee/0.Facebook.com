#include "Server.hpp"

int main()
{
    try
    {
        Server srv;
        srv.start();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}