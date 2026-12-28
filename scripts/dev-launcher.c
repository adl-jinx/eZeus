#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    const char *home = getenv("HOME");
    if (!home || chdir(home) || chdir("Games/eZeus Dev/eZeus/Bin")) {
        perror("Cannot open eZeus Dev installation");
        return 1;
    }
    if (!freopen("../launch.log", "w", stdout) || dup2(1, 2) < 0) return 1;
    setenv("EZEUS_DEV", "1", 1);
    execl("./eZeus", "eZeus", (char *)NULL);
    perror("Cannot start eZeus Dev");
    return 1;
}
