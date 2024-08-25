#include "Client.hpp"


Client::Client(){
}

Client::~Client()
{
}

void Client::set_nick(string nick){
    nickname = nick;
    cout << nickname << endl;
}

void Client::set_user(string user)
{
    username = user;
    cout << username << endl;
}
