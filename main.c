#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 9090
#define BUFFER_SIZE 1024

void sendHTML(int* sock,const char *file){
	FILE* html = fopen(file,"r");
	if(!html){
		perror("Non existing HTML file!");
		return;
	}
	
	char buffer[BUFFER_SIZE] = {0};
	size_t read = 0;

	char *header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
	send(*sock, header, strlen(header), 0);

	while ((read = fread(buffer,sizeof(buffer[0]),BUFFER_SIZE,html)) > 0)
	{
		send(*sock,buffer,read,0);
	}
	

	fclose(html);
}
char *paser_route(const char *route){
	if (strcmp(route,"home") == 0){
		return "static/index.html";
	}else if (strcmp(route,"about") == 0){
		return "static/about.html";
	}else if (strcmp(route, "favicon") == 0){
		return "static/bruh.ico";
	}
	
	return "static/notfound.html";
}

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

		char receiveBuffer[BUFFER_SIZE] = {0};
		recv(*clientSocket,receiveBuffer,BUFFER_SIZE,0);
		char* token = receiveBuffer + 5;
		char* route = strtok(token," ");
		printf("%s\n",route);
		


		sendHTML(clientSocket,paser_route(route));


		close(*clientSocket);
		printf("client disconnected!\n"); 
		free(clientSocket);
	}

	close(serverSock);

	return 0;
}
