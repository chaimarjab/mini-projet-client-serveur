CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGETS = clientUDP serveurUDP

HOTE    = localhost
PORT    = 5000

all: $(TARGETS)

clientUDP: clientUDP.c
	$(CC) $(CFLAGS) -o $@ $<

serveurUDP: serveurUDP.c
	$(CC) $(CFLAGS) -o $@ $<

run-serveur: serveurUDP
	./serveurUDP $(PORT)

run-client: clientUDP
	./clientUDP $(HOTE) $(PORT)

clean:
	rm -f $(TARGETS) *.o
