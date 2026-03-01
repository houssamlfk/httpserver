#include "Server.h"
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>

struct Server server_constructor(int domain, int port, int protocol, u_long interface, int service, int backlog, void(*launch)(struct Server* server)){
	struct Server server;
	server.domain = domain;
	server.port = port;
	server.protocol = protocol;
	server.interface = interface;
	server.service = service;
	server.backlog = backlog;
	
	server.address.sin_family = domain;
	server.address.sin_port = htons(port);
	server.address.sin_addr.s_addr = htonl(interface);

	server.socket = socket(domain, service, protocol);
	if(server.socket == 0){
		perror("Failed to connect socket...");
		exit(1);
	}
	if(bind(server.socket, (struct sockaddr*)&server.address, sizeof(server.address)) < 0){
		perror("Failed to bind socket...");
		exit(1);
	}

	if(listen(server.socket, server.backlog) < 0){
		perror("Failed to listen to connections...");
		exit(1);
	}
	
	server.launch = launch;
	return server;
}
