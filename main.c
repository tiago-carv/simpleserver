#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

#define PORT 9090
#define BUFFER_SIZE 1024


int main (){
	
	int serverSock;

	if((serverSock = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		perror("could not get our server socket fd ;-;");
		return -1;
	}

	struct sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	serverAddr.sin_port = htons(PORT);	

	if(bind(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0){
		perror("could not bind server socket and adress");
		return -1;
	}	
	
	if(listen(serverSock, 5) < 0){
		perror("could not listen on server socket and ip");
		return -1;
	}

	printf("listening on port %d\n", PORT);

	while(1){
		struct sockaddr_in clientAddr;
		socklen_t clientlen = sizeof(clientAddr);
		int* clientSocket = malloc(sizeof(int));
		if ((*clientSocket = accept(serverSock, (struct sockaddr*)&clientAddr, &clientlen)) < 0)
		{
			perror("could not accept client!\n");
			continue;;
		}
		
		printf("client connected!\n");
		
		close(*clientSocket);
		printf("client disconnected!\n"); 
		free(clientSocket);
	}

	close(serverSock);

	return 0;
}
