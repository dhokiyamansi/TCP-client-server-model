#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#define BACKLOG 5
#define BUFFER_SIZE 1024
#define PORT 8080
#define SA struct sockaddr

static int is_quit_command(const char *line)
{
	size_t len = strcspn(line, "\r\n");

	return len == 4 && strncmp(line, "QUIT", 4) == 0;
}

static int send_all(int sockfd, const char *message)
{
	size_t total = 0;
	size_t length = strlen(message);

	while (total < length) {
		ssize_t sent = send(sockfd, message + total, length - total, 0);

		if (sent < 0) {
			if (errno == EINTR)
				continue;
			return -1;
		}
		if (sent == 0)
			return -1;

		total += (size_t)sent;
	}

	return 0;
}

static int print_received_lines(char *line, size_t *line_len,
				const char *data, ssize_t data_len,
				const char *peer_name)
{
	for (ssize_t i = 0; i < data_len; i++) {
		if (*line_len >= BUFFER_SIZE - 1) {
			line[*line_len] = '\0';
			printf("\n%s: %s\n", peer_name, line);
			*line_len = 0;
		}

		line[(*line_len)++] = data[i];
		if (data[i] == '\n') {
			line[*line_len] = '\0';
			printf("\n%s: %s", peer_name, line);

			if (is_quit_command(line))
				return 1;

			*line_len = 0;
		}
	}

	return 0;
}

static void chat_loop(int connfd)
{
	char input[BUFFER_SIZE];
	char recvbuf[BUFFER_SIZE];
	char line[BUFFER_SIZE];
	size_t line_len = 0;

	printf("Connected. Type messages and press Enter. Type QUIT to end the chat.\n");
	printf("Server: ");
	fflush(stdout);

	for (;;) {
		fd_set readfds;
		int maxfd = connfd > STDIN_FILENO ? connfd : STDIN_FILENO;
		int ready;

		FD_ZERO(&readfds);
		FD_SET(connfd, &readfds);
		FD_SET(STDIN_FILENO, &readfds);

		ready = select(maxfd + 1, &readfds, NULL, NULL, NULL);
		if (ready < 0) {
			if (errno == EINTR)
				continue;
			perror("select");
			break;
		}

		if (FD_ISSET(connfd, &readfds)) {
			ssize_t received = recv(connfd, recvbuf, sizeof(recvbuf), 0);

			if (received < 0) {
				if (errno == EINTR)
					continue;
				perror("recv");
				break;
			}
			if (received == 0) {
				if (line_len > 0) {
					line[line_len] = '\0';
					printf("\nClient: %s\n", line);
				}
				printf("\nClient closed the connection.\n");
				break;
			}

			if (print_received_lines(line, &line_len, recvbuf, received,
						 "Client")) {
				printf("\nQUIT received. Closing connection.\n");
				break;
			}

			printf("Server: ");
			fflush(stdout);
		}

		if (FD_ISSET(STDIN_FILENO, &readfds)) {
			if (fgets(input, sizeof(input), stdin) == NULL) {
				strcpy(input, "QUIT\n");
				if (send_all(connfd, input) < 0)
					perror("send");
				printf("\nInput closed. Sent QUIT and closing connection.\n");
				break;
			}

			if (send_all(connfd, input) < 0) {
				perror("send");
				break;
			}

			if (is_quit_command(input)) {
				printf("QUIT sent. Closing connection.\n");
				break;
			}

			printf("Server: ");
			fflush(stdout);
		}
	}
}

int main(void)
{
	int sockfd;
	int connfd;
	int option = 1;
	struct sockaddr_in servaddr;
	struct sockaddr_in cliaddr;
	socklen_t len = sizeof(cliaddr);
	char client_ip[INET_ADDRSTRLEN];

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		perror("socket");
		return EXIT_FAILURE;
	}
	printf("Socket successfully created.\n");

	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &option,
		       sizeof(option)) < 0) {
		perror("setsockopt");
		close(sockfd);
		return EXIT_FAILURE;
	}

	memset(&servaddr, 0, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port = htons(PORT);

	if (bind(sockfd, (SA *)&servaddr, sizeof(servaddr)) < 0) {
		perror("bind");
		close(sockfd);
		return EXIT_FAILURE;
	}
	printf("Socket successfully bound to port %d.\n", PORT);

	if (listen(sockfd, BACKLOG) < 0) {
		perror("listen");
		close(sockfd);
		return EXIT_FAILURE;
	}
	printf("Server listening on port %d.\n", PORT);

	connfd = accept(sockfd, (SA *)&cliaddr, &len);
	if (connfd < 0) {
		perror("accept");
		close(sockfd);
		return EXIT_FAILURE;
	}

	if (inet_ntop(AF_INET, &cliaddr.sin_addr, client_ip,
		      sizeof(client_ip)) == NULL)
		strcpy(client_ip, "unknown");
	printf("Client connected from %s:%d.\n", client_ip, ntohs(cliaddr.sin_port));

	chat_loop(connfd);

	close(connfd);
	close(sockfd);
	return EXIT_SUCCESS;
}
