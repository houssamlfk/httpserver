#include "Server.h"
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

void launch(struct Server* server){
	int address_length = sizeof(server->address);
	char buffer[30000];
	char* message = "HTTP/1.1 200 OK\nDate: Sun, 01 Mar 2026 00:00:00 GMT\nContent-Type: text/html; charset=utf-8\nContent-Length: 38\nConnection: close\n\n<p style=\"color: red;\">Hello World!</p>";
	while(1){
		printf("===== WAITING FOR CONNECTION =====\n");
		int new_socket = accept(server->socket, (struct sockaddr*)&server->address, (socklen_t *)&address_length);
		read(new_socket, buffer, 30000);
		printf("%s\n", buffer);
		write(new_socket, message, strlen(message));
		close(new_socket);
	}
}
int main(){
	struct Server server = server_constructor(AF_INET, 8080, 0, INADDR_ANY, SOCK_STREAM, 10, launch);
	server.launch(&server);
}
