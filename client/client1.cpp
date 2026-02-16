#include<iostream>
#include<winsock2.h>
#include<ws2tcpip.h>
#include<thread>
#include<string>

using namespace std;

#pragma comment(lib,"ws2_32.lib")

bool Initialise() {
    WSADATA data;
    return WSAStartup(MAKEWORD(2,2),&data) == 0;
}

void sendMsg(SOCKET s) {
    cout<<"Enter your chat name"<<endl;
    string name;
    getline(cin, name);
    string message;

    while(1) {
        getline(cin,message);
        string msg = name + " : " + message;
        int byteSent = send(s, msg.c_str(),msg.length(),0);

        if(byteSent == SOCKET_ERROR) {
            cout<<"error sending message";
            break;
        }

        if(message == "quit") {
            cout<<"Stopping the application"<<endl;
            break;
        }
    }

    closesocket(s);
    WSACleanup();

}

void recieveMsg(SOCKET s) {
    char buffer[4096];
    int recvlength;
    string msg = "";

    while(1) {
        recvlength = recv(s,buffer,sizeof(buffer),0);
        if(recvlength <= 0) {
            cout<<"disconnected from server"<<endl;
            break;
        }
        else {
            msg = string(buffer,recvlength);
            cout<<msg<<endl;
        }
    }
    closesocket(s);
    WSACleanup();
}

int main() {
    if(!Initialise()) {
        cout<<"Winsock Initialisation failed"<<endl;
        return 1;
    }

    SOCKET s = socket(AF_INET,SOCK_STREAM,0);
    if(s == INVALID_SOCKET) {
        cout<<"Socket creation failed"<<endl;
        return 1;
    }

    int port = 12345;

    // Create address Structure
    string serveraddress = "127.0.0.1";
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);

    // convert the ipaddress (0.0.0.0) put it inside the sin family in binary form

    if(inet_pton(AF_INET, serveraddress.c_str(),&serveraddr.sin_addr) != 1) {
        cout<<"setting address structue failed"<<endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // connect
    if(connect(s,reinterpret_cast<sockaddr*>(&serveraddr),sizeof(serveraddr)) == SOCKET_ERROR ) {
        cout<<"not able to connect to server"<<endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout<<"connected to server successfully"<<endl;

    thread senderThread(sendMsg,s);
    thread recieverThread(recieveMsg,s);
    
    senderThread.join();
    recieverThread.join();


    return 0;
}
