#include<iostream>
#include<Winsock2.h>
#include<WS2tcpip.h>
#include<tchar.h>
#include<thread>
#include<vector>
#include <algorithm>

using namespace std;


bool Initialise() {
    WSADATA data;
    return WSAStartup(MAKEWORD(2,2),&data) == 0;
}

void InteractWithClient(SOCKET ClientSoc, vector<SOCKET>& clients) {
    char buffer[4096];

    while(1) {
        int bytesrecvd = recv(ClientSoc,buffer,sizeof(buffer),0);

        if(bytesrecvd <= 0) {
            cout<<"client disconnected"<<endl;
            break;
        }
        else {
            string message(buffer, bytesrecvd);
            cout << "message from client : " << message << endl;


            for(auto client : clients) {
                if(client != ClientSoc) {
                    send(client, message.c_str(),message.length(),0);
                }
            }
        }
    }

    auto it = find(clients.begin(),clients.end(),ClientSoc);
    if(it != clients.end()) {
        clients.erase(it);
    }
    
    closesocket(ClientSoc);
}

int main() {

    cout<<"temp1"<<endl;
    if(!Initialise()) {
        cout<<"Winsock Initialisation failed"<<endl;
        return 1;
    }
    cout<<"temp2"<<endl;
    SOCKET listenSoc = socket(AF_INET,SOCK_STREAM,0);
    if(listenSoc == INVALID_SOCKET) {
        cout<<"Socket creation failed"<<endl;
        return 1;
    }
    cout<<"temp3"<<endl;
    int port = 12345;

    // Create address Structure
    sockaddr_in serveraddr{};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);

    // convert the ipaddress (0.0.0.0) put it inside the sin family in binary form

    if(inet_pton(AF_INET, "0.0.0.0",&serveraddr.sin_addr) != 1) {
        cout<<"setting address structue failed"<<endl;
        closesocket(listenSoc);
        WSACleanup();
        return 1;
    }

    //bind
    if(bind(listenSoc , reinterpret_cast<sockaddr*>(&serveraddr),sizeof(serveraddr))) {
        cout<<"bind Failed"<<endl;
        closesocket(listenSoc);
        WSACleanup();
        return 1;
    }

    //listen 
    if(listen(listenSoc, SOMAXCONN) == SOCKET_ERROR) {
        cout<<"listen failed"<<endl;
        closesocket(listenSoc);
        WSACleanup();
        return 1;
    }

    cout<<"Server has started on port : "<<port<<endl;
    vector<SOCKET> clients;

    while(1) {
        // accept
        SOCKET ClientSoc = accept(listenSoc,nullptr,nullptr);
        if(ClientSoc == INVALID_SOCKET) {
            cout<<"Invalid client socket"<<endl;
        }
        clients.push_back(ClientSoc);

        thread t1(InteractWithClient, ClientSoc,std::ref(clients));
        t1.detach();
    }

    closesocket(listenSoc);
    WSACleanup();

    cout<<"closing server"<<endl;
    return 0;

}
