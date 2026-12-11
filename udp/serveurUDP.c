#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define NMAX 100

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage : %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); exit(EXIT_FAILURE); }

    struct sockaddr_in serv, cli;
    memset(&serv, 0, sizeof serv);
    serv.sin_family      = AF_INET;
    serv.sin_addr.s_addr = htonl(INADDR_ANY);
    serv.sin_port        = htons(atoi(argv[1]));

    if (bind(sock, (struct sockaddr *)&serv, sizeof serv) < 0) {
        perror("bind"); exit(EXIT_FAILURE);
    }

    srand(time(NULL));
    printf("Serveur UDP en attente sur le port %s...\n", argv[1]);

    while (1) {
        uint32_t n_net;
        socklen_t clilen = sizeof cli;

        ssize_t r = recvfrom(sock, &n_net, sizeof n_net, 0,
                             (struct sockaddr *)&cli, &clilen);
        if (r != sizeof n_net) continue;

        int n = ntohl(n_net);
        printf("Recu de %s:%d -> n = %d\n",
               inet_ntoa(cli.sin_addr), ntohs(cli.sin_port), n);

        if (n < 1 || n > NMAX) {
            fprintf(stderr, "n hors limites, ignore\n");
            continue;
        }

        uint32_t reponse[NMAX];
        for (int i = 0; i < n; i++)
            reponse[i] = htonl(rand() % 1000);   /* nombres tirés au sort */

        if (sendto(sock, reponse, n * sizeof(uint32_t), 0,
                   (struct sockaddr *)&cli, clilen) < 0)
            perror("sendto");
    }
    close(sock);
    return 0;
}
