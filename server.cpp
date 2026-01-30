#include <iostream>
#include <string>
#include <deque>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

void runServer(int port){
	int serverSocket, clientSocket;
	struct sockaddr_in serverAddy, clientAddy;
	socklen_t clientAddyLen = sizeof(clientAddy);
	if((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		exit(EXIT_FAILURE);
	}

	memset(&serverAddy, 0, sizeof(serverAddy));
	serverAddy.sin_family = AF_INET;
	serverAddy.sin_addr.s_addr = INADDR_ANY;
	serverAddy.sin_port = htons(port);

	if(bind(serverSocket, (struct sockaddr*)&serverAddy, sizeof(serverAddy)) < 0){
		close(serverSocket);
		exit(EXIT_FAILURE);
	}
	if(listen(serverSocket, 5) < 0){
		close(serverSocket);
                exit(EXIT_FAILURE);
	}

	while(true){
		clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddy, &clientAddyLen);
		if(clientSocket < 0){
			continue;
		}
		char buffer[1024];
	        ssize_t bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
                if(bytes > 0){
			buffer[bytes] = '\0';
			cout << "Client sent: " << buffer << endl;
			string message = "Welcome to the server running on REPTILIAN";
                	send(clientSocket, message.c_str(), message.length(), 0);
		}
        	close(clientSocket);
	}
	close(serverSocket);
}

int main(int argc, char* argv[]){
	if(argc != 2){
		return -1;
	}
	int port = atoi(argv[1]);
	runServer(port);
	return 0;
}
