#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include<string>
#include <sstream>
#pragma comment(lib,"Ws2_32.lib")

using namespace std;

bool ends_with(string str,string s){
    if (str.size() < s.size()){
        return false;
    }
    return equal(s.rbegin(), s.rend(), str.rbegin());
}

bool starts_with(string str,string s){
    int n=s.length();
    string sub="";
    int i=0;
    for(i=0;i<n;i++){
        sub+=str[i];
    }
    return sub==s;
}

string get_type(string path){
    if(ends_with(path,".html")){
        return "text/html";
    }
    if(ends_with(path,".css")){
        return "text/css";
    }
    if(ends_with(path,".js")){
        return "application/javascript";
    }
    return "text/plain";
    
}

string read_file(string path){
    ifstream file(path,ios::binary);
    if(!file.is_open()){
        return "";
    }
    ostringstream ss;
    ss<<file.rdbuf();
    return ss.str();
}

int main(){
    WSAData wsaData;
    SOCKET serverSocket,clientSocket;
    struct sockaddr_in serverAddr,clientAddr;
    int port=8080;
    int clientAddrSize=sizeof(clientAddr);

    if(WSAStartup(MAKEWORD(2,2),&wsaData)!=0){
        cerr<<"WSAStartup failed\n";
        return 1;
    }

    serverSocket=socket(AF_INET,SOCK_STREAM,0);
    if(serverSocket==INVALID_SOCKET){
        cerr<<"Socket creation failed\n";
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family=AF_INET;
    serverAddr.sin_addr.s_addr=INADDR_ANY;
    serverAddr.sin_port=htons(port);

    if(bind(serverSocket,(struct sockaddr*) &serverAddr,sizeof(serverAddr))==SOCKET_ERROR){
        cerr<<"Bind Failed\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if(listen(serverSocket,5)==SOCKET_ERROR){
        cerr<<"Listen failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout<<"Server running at http://localhost:"<<port<<"\n";

    while(true){
        clientSocket=accept(serverSocket,(struct sockaddr*) &clientAddr,&clientAddrSize);;
        if(clientSocket==INVALID_SOCKET){
            cerr<<"Accept Failed.\n";
            continue;
        }

        char buffer[4096]={0};
        int bytesReceived=recv(clientSocket,buffer,sizeof(buffer)-1,0);
        if(bytesReceived<=0){
            closesocket(clientSocket);
            continue;
        }

        string request(buffer);
        string filepath="index.html";

        if(starts_with(request,"GET ")){
            size_t pos1=request.find(' ')+1;
            size_t pos2=request.find(' ',pos1);
            string path=request.substr(pos1,pos2-pos1);
            if(path!="/"){
                filepath=path.substr(1);
                if(filepath=="END"){
                    break;
                }
            }
        }

        string content=read_file(filepath);
        string type=get_type(filepath);

        ostringstream response;
        if(content.empty()){
            response<<"HTTP/1.1 404 Not found\r\n"
                    <<"Content-Type: text/plain\r\n\r\n"
                    <<"404 Not Found";
        }
        else{
            response<<"HTTP/1.1 200 OK\r\n"
                    <<"Content-Type: "<<type<<"\r\n"
                    <<"Content-Lenght: "<<content.size()<<"\r\n\r\n"
                    <<content;
        }

        string res=response.str();
        send(clientSocket,res.c_str(),res.size(),0);

        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}