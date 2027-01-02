/* Triforce co-op server on its own: src/server.h, until it is stopped.

   Usage: triforce-coop-server [--port N] [--bind ADDR] [--max-lobbies N] */
#include "server.h"

#ifdef _WIN32
/* (QuickEdit off while it runs: a click in a classic console window starts a selection, which holds the log's next line, and every
   lobby with it, until it ends. Back as it was at the end, Ctrl+C too: the window may be a shell's) */
static DWORD console_was;
static BOOL WINAPI console_back(DWORD why) {
    (void)why;
    if (console_was) SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), console_was | ENABLE_EXTENDED_FLAGS);
    return FALSE;   /* (and it ends as it would) */
}
static void console_no_select(void) {
    const HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    if (!GetConsoleMode(in, &console_was)) return;
    SetConsoleCtrlHandler(console_back, TRUE);
    SetConsoleMode(in, (console_was & ~(DWORD)ENABLE_QUICK_EDIT_MODE) | ENABLE_EXTENDED_FLAGS);
}
#endif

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
#ifdef _WIN32
    console_no_select();
    const int r = np_server_run(port, bind_to, NULL);
    console_back(0);
    return r;
#else
    return np_server_run(port, bind_to, NULL);
#endif
}
