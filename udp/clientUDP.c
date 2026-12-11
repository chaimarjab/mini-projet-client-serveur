#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define NMAX 100

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <hote> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof hints);
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;

    int err = getaddrinfo(argv[1], argv[2], &hints, &res);
    if (err != 0) {
        fprintf(stderr, "getaddrinfo : %s\n", gai_strerror(err));
        exit(EXIT_FAILURE);
    }

    int sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock < 0) { perror("socket"); exit(EXIT_FAILURE); }

    /* timeout de 5 s pour ne pas bloquer si le serveur est absent */
    struct timeval tv = {5, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);

    srand(time(NULL));
    int n = rand() % NMAX + 1;            /* entre 1 et NMAX */
    printf("Envoi de n = %d au serveur\n", n);

    uint32_t n_net = htonl(n);
    if (sendto(sock, &n_net, sizeof n_net, 0,
               res->ai_addr, res->ai_addrlen) < 0) {
        perror("sendto"); exit(EXIT_FAILURE);
    }

    uint32_t buf[NMAX];
    ssize_t r = recvfrom(sock, buf, sizeof buf, 0, NULL, NULL);
    if (r < 0) { perror("recvfrom"); exit(EXIT_FAILURE); }

    int nb = r / sizeof(uint32_t);
    printf("Reponse du serveur (%d nombres) :\n", nb);
    for (int i = 0; i < nb; i++)
        printf("%u ", ntohl(buf[i]));
    printf("\n");

    freeaddrinfo(res);
    close(sock);
    return 0;
}
