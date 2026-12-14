/* Triforce co-op server on its own: src/server.h, until it is stopped.

   Usage: triforce-coop-server [--port N] [--bind ADDR] [--max-lobbies N] */
#include "server.h"

int main(int argc, char **argv) {
    int port = NP_DEFAULT_PORT;
    const char *bind_to = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--port") && i + 1 < argc) port = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--bind") && i + 1 < argc) bind_to = argv[++i];
        else if (!strcmp(argv[i], "--max-lobbies") && i + 1 < argc) max_lobbies = atoi(argv[++i]);
        else {
            fprintf(stderr, "usage: %s [--port N] [--bind ADDR] [--max-lobbies N]\n", argv[0]);
            return 2;
        }
    }
    if (port <= 0 || port > 65535 || max_lobbies <= 0 || max_lobbies > 4096) {
        fprintf(stderr, "a port 1-65535 and 1-4096 lobbies, please\n");
        return 2;
    }
    return np_server_run(port, bind_to, NULL);
}
