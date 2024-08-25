#include"Server.hpp"

Server::Server(int port, const string &password)  : _port(port), _password(password), socketD(-1){
}

void   Server::setupserver(){
    socketD = socket(AF_INET, SOCK_STREAM, 0);
    if (socketD < 0){
        cerr << "Failed to set up server\n";
        close(socketD);
        exit(EXIT_FAILURE);
    }
    int opt = 1;
    if(setsockopt(socketD, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0){
        cerr << "Failed to setsocketopt\n";
        exit(EXIT_FAILURE);
    }
    struct sockaddr_in sock_add;
    memset(&sock_add, 0, sizeof(sock_add));
    sock_add.sin_family = AF_INET;
    sock_add.sin_port = htons(_port);
    sock_add.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(socketD, (struct sockaddr*)&sock_add, sizeof(sock_add)) < 0)
    {
        cerr << "Failed to bind\n";
        close(socketD);
        exit(EXIT_FAILURE);
    }
    else
        cout << "server id bind\n";
    if(listen(socketD, 5) < 0){
        cerr << "Failed to listen\n";
        close(socketD);
        exit(EXIT_FAILURE);
    }
    else 
        cout << "server is listen\n";
    
    fcntl(socketD, F_SETFL, O_NONBLOCK);

    struct pollfd serverpfd;
    serverpfd.fd = socketD;
    serverpfd.events = POLLIN;
    pollfds.push_back(serverpfd);
    cout << "Waiting for a connection..." << std::endl;
}
void Server::run(){
    setupserver();
    while(1){
        int pollcount = poll(&pollfds[0], pollfds.size(), -1);
        if(pollcount < 0){
            cerr << "Failed to poll\n";
            break; 
        }
        for(size_t i = 0; i < pollfds.size(); i++){
            if(pollfds[i].revents & POLLIN){
                if(pollfds[i].fd == socketD)
                    acceptNewClient();
                else 
                    handleClientMessage(pollfds[i].fd);
            }
        }
    }
}

void Server::acceptNewClient(){
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    socklen_t client_len = 0;
    int clientFd = accept(socketD, (struct sockaddr*) &client_addr, &client_len);
    if(clientFd  < 0){
        cerr << "Failed to accept\n";
        return;
    }
    else 
        cout << "server accept client >> " << clientFd << endl;
    fcntl(clientFd, F_SETFL, O_NONBLOCK);
        struct pollfd pfd;
        pfd.fd = clientFd;
        pfd.events = POLLIN | POLLOUT;
        pollfds.push_back(pfd);
        clients[clientFd] = "";
}

void Server::handleClientMessage(int clientfd){
    char buffer[512];
    memset(buffer, 0, sizeof(buffer));
    int nbytes = recv(clientfd, buffer, sizeof(buffer)- 1, 0);

    if(nbytes <= 0)
            removeclient(clientfd);
    else{
        buffer[nbytes] = '\0';
        string message = buffer;
        check_buffer(message, clientfd);
        // std::stringstream iss;
        // iss << message;
        // string rec;
        // while (std::getline(iss, rec, '\n')){
        //     if (!rec.compare(0 , 4, "PASS")){
        //         std::stringstream iss;
        //         string skip , pass;
        //         iss << rec; 
        //         iss >> skip >> pass;
        //         if (pass.compare(0, _password.length(), _password))
        //             removeclient(clientfd);
        //     }
        //     else if (!rec.compare(0 , 4, "NICK")){
        //         std::stringstream iss;
        //         string skip , pass;
        //         iss << rec; 
        //         iss >> skip >> pass;
        //         Client.set_nick(pass);
        //     }
        //     else if (!rec.compare(0 , 4, "USER")){
        //         std::stringstream iss;
        //         string skip , pass;
        //         iss << rec; 
        //         iss >> skip >> pass;
        //         Client.set_user(pass);
        //     }
        // }
    }
}

void Server::check_buffer(string message, int clientfd){
    Client Client;
    std::stringstream iss;
    iss << message;
    string rec;
    while (std::getline(iss, rec, '\n')){
        if (!rec.compare(0 , 4, "PASS")){
            std::stringstream iss;
            string skip , pass;
            iss << rec; 
            iss >> skip >> pass;
            if (pass.compare(0, _password.length(), _password))
                removeclient(clientfd);
        }
        else if (!rec.compare(0 , 4, "NICK")){
            std::stringstream iss;
            string skip , pass;
            iss << rec; 
            iss >> skip >> pass;
            Client.set_nick(pass);
        }
        else if (!rec.compare(0 , 4, "USER")){
            std::stringstream iss;
            string skip , pass;
            iss << rec; 
            iss >> skip >> pass;
            Client.set_user(pass);
        }
    }
}
void Server::removeclient(int clientfd){
    close(clientfd);
    for(vector<struct pollfd>::iterator it = pollfds.begin(); it != pollfds.end(); it++){
        if(it->fd == clientfd){
            pollfds.erase(it);
            cout << "Client disconnected: " << clientfd << endl;
            break;
        }
    }
    clients.erase(clientfd);
}

Server::~Server(){
    
}
