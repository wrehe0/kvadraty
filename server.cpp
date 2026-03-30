#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdlib>
#include <cmath>
#include "Klukina_math.h"

const int PORT=8080;
const int BUFFER_SIZE=1024;
int main(){
    std::cout<<"ping";
    int serverSocket = socket(AF_INET,SOCK_STREAM,0);//семейство тип протокол
    if(serverSocket<0){
        std::cerr<<" error ошибка создания сокета "<< std::endl;
        return 1;
    }
    std::cout<<" сокет создан ";//
    
    sockaddr_in serverAddr;//структура
    memset(&serverAddr,0,sizeof(serverAddr)); //куда что сколько
    serverAddr.sin_family= AF_INET;
    serverAddr.sin_port  = htons(PORT);//host to network short
    serverAddr.sin_addr.s_addr = INADDR_ANY;//все интерфейсы

    if(bind(serverSocket,(sockaddr*)&serverAddr,sizeof(serverAddr)) < 0){//сокет адресс размер
        std::cerr<<" error bind ";
        close(serverSocket);
        return 2; 
    }
    std::cout<<" сокет привязан к порту ";

    if(listen(serverSocket,3)<0){ //сокет. размер очереди ожидающих соединений
    std::cout<<" ошибка очереди ";
    close(serverSocket);
    return 3; }
    std::cout<<" сервер слушает "<<PORT;
    
    std::cout<<" ожидаем клиента ";
    sockaddr_in clientAddr;
    socklen_t clientAddrSize = sizeof(clientAddr);
    int clientSocket = accept(serverSocket,(sockaddr*)&clientAddr,&clientAddrSize); //сокет адресс размер
    if(clientSocket<0){
        close(serverSocket);
        return 4;}

    //перобразование ип адресса в строчку
    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET,&clientAddr. sin_addr,clientIP,INET_ADDRSTRLEN);//семейство, адрес, размер буффера
    std::cout<<" клиент подключен "<<clientIP;

    char buffer [BUFFER_SIZE];
    while(true){
        memset(buffer,0,BUFFER_SIZE);
        int bytesRecievd=recv(clientSocket,buffer,BUFFER_SIZE-1,0);//сокет буффер размер буффера плагин
        if(bytesRecievd <=0){
            std::cout<<" клиент отключился ";
            break;
        }
        std::string message(buffer);
        if(message == "exit"){
            std::cout<<" exit ";
            break;
        }
        std::string responce;//
        if(message =="ping"){
            responce = "pong";
        }
        else{
            responce = "неизвестный элемент";
        }
        std::cout<<" отправка ";
        send(clientSocket,responce.c_str(),responce.length(),0);//сокет данные размер флаги
    }
    close(clientSocket);
    close(serverSocket);
    return 0;
    
}
int kavad (int argc, char* argv[]){
    setlocale(LC_ALL, "RU");
    if (argc < 3) {
        std::cerr << "Ошибка: нужно 2 аргумента: длинна и высота " << std::endl;
        std::cerr << "Пример: ./app 30 3 " << std::endl;
        return 1;
    }
    int a = atoi(argv[1]); // длинна 
    int b = atoi(argv[2]); // высота
    if ( b > a ){
        std::cerr << "ERROR"<<std::endl;
    }
    int result;
    result = needmath(a, b);
    std::cout << result << std::endl;
    return 0;
}
