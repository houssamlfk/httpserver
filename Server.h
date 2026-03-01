#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>
#include <sys/socket.h>


struct Server {
	int domain;
	int port;
	int protocol;
	u_long interface;
	int service;
	int backlog;

	struct sockaddr_in address;

	int socket;

	void(*launch)(struct Server* server) ;
};

struct Server server_constructor(int domain, int port, int protocol, u_long interface, int service, int backlog, void(*launch)(struct Server* server));

#endif
