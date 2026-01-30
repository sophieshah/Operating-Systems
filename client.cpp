#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;
#define SERVER_ADDRESS "127.0.0.1"

int main(int argc, char* argv[]){
	if(argc !=2){
		return -1;
	}
	int port = atoi(argv[1]);
	int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
	if(clientSocket < 0){
		return -1;
	}
	struct sockaddr_in serverAddy;
	memset(&serverAddy, 0, sizeof(serverAddy));
	serverAddy.sin_family = AF_INET;
	serverAddy.sin_port = htons(port);
	inet_pton(AF_INET, SERVER_ADDRESS, &serverAddy.sin_addr);

	if(connect(clientSocket, (struct sockaddr*)&serverAddy, sizeof(serverAddy)) < 0){
		close(clientSocket);
		return -1;
	}
	string message = "Sophia Shah: 60602192";
	send(clientSocket, message.c_str(), message.length(), 0);
	char buffer[1024];
	ssize_t bytes = recv(clientSocket, buffer, sizeof(buffer) -1, 0);
	if(bytes > 0){
		buffer[bytes] = '\0';
		cout << "Server sent: " << buffer<<endl;
	}
	close(clientSocket);
	return 0;
}
