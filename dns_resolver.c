#define _GNU_SOURCE
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
	int s, n;
	char buf[500];
	char choice_buf[10];
	
	struct sockaddr_storage ss;
	struct sockaddr_in *sa4 = (struct sockaddr_in *)&ss;
	struct sockaddr_in6 *sa6 = (struct sockaddr_in6 *)&ss;

	struct addrinfo hints;
	struct addrinfo* result, * rp;
	char ip_str[INET6_ADDRSTRLEN];

	while (1) {

		printf("Enter 1: resolve IP-address to domain name\n");
		printf("Enter 2: resolve domain name to IP-address\n");
		printf("Enter 3 to exit\n");
		printf("> ");

		if (fgets(choice_buf, sizeof(choice_buf), stdin) == NULL) break;
		n = atoi(choice_buf);
		
		if (n == 1) {
			memset(&ss, 0, sizeof(ss));

			printf("Enter IP-addr: ");
			fgets(buf, sizeof(buf), stdin);
			buf[strcspn(buf, "\n")] = 0;

			if (inet_pton(AF_INET, buf, &sa4->sin_addr) == 1) {
				sa4->sin_family = AF_INET;
			} else if (inet_pton(AF_INET6, buf, &sa6->sin6_addr) == 1) {
				sa6->sin6_family = AF_INET6;
			} else {
				fprintf(stderr, "Invalid IP address format!\n");
				continue;
			}

			s = getnameinfo((struct sockaddr *)&ss, sizeof(ss), buf, sizeof(buf), NULL, 0, NI_NAMEREQD);

			if (s != 0) {
				fprintf(stderr, "getnameinfo error: %s\n", gai_strerror(s));
			} else {
				printf("Hostname: %s\n", buf);
			}
		} else if (n == 2) {
			memset(&hints, 0, sizeof(hints));
			hints.ai_family = AF_UNSPEC;
			hints.ai_socktype = SOCK_STREAM;
			
			printf("Enter Domain Name: ");
			fgets(buf, sizeof(buf), stdin);
			buf[strcspn(buf, "\n")] = 0;

			s = getaddrinfo(buf, NULL, &hints, &result);

			if (s != 0) {
				fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(s));
				continue;
			}

			printf("Results for %s:\n", buf);
			for (rp = result; rp != NULL; rp = rp->ai_next) {
				void *addr;
				char *ipver;

				if (rp->ai_family == AF_INET) {
					struct sockaddr_in *ipv4 = (struct sockaddr_in *)rp->ai_addr;
					addr = &(ipv4->sin_addr);
					ipver = "IPv4";
				} else {
					struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)rp->ai_addr;
					addr = &(ipv6->sin6_addr);
					ipver = "IPv6";
				}

				inet_ntop(rp->ai_family, addr, ip_str, sizeof(ip_str));
				printf("  %s: %s\n", ipver, ip_str);
			}
			freeaddrinfo(result);
		} else if (n == 3) {
			break;
		}
	}

	return 0;
}