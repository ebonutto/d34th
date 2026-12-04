#include <arpa/inet.h>
#include <sys/socket.h>

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define PORT 4242
#define BUFFER_SIZE 1024

int main(void)
{
	int					sockfd;
	int					clientfd;
	struct sockaddr_in	server;
	struct sockaddr_in	client;
	socklen_t			client_len;
	char				buffer[BUFFER_SIZE];
	ssize_t				bytes_received;

	printf("[*] Creating TCP socket...\n");

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		perror("[!] socket");
		return (1);
	}

	memset(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_port = htons(PORT);
	server.sin_addr.s_addr = htonl(INADDR_ANY);

	printf("[*] Binding server to port %d...\n", PORT);

	if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
		perror("[!] bind");
		close(sockfd);
		return (1);
	}

	printf("[*] Listening for connections...\n");

	if (listen(sockfd, 5) < 0) {
		perror("[!] listen");
		close(sockfd);
		return (1);
	}

	client_len = sizeof(client);
	clientfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
	if (clientfd < 0) {
		perror("[!] accept");
		close(sockfd);
		return (1);
	}

	printf("[+] Client connected: %s\n", inet_ntoa(client.sin_addr));

	bytes_received = recv(clientfd, buffer, sizeof(buffer) - 1, 0);
	if (bytes_received > 0) {
		buffer[bytes_received] = '\0';
		printf("[+] Received: %s\n", buffer);
	} else if (bytes_received == 0) {
		printf("[*] Client disconnected\n");
	} else {
		perror("[!] recv");
	}

	close(clientfd);
	close(sockfd);
	return (0);
}