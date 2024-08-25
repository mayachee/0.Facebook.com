#pragma once

#include"Server.hpp"

using std::string;

class Client
{
    private:

        string nickname;
        string username;
        bool flag;

    public:

        Client();
        ~Client();
        void set_nick(string );
        void set_user(string );
};


