#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>



int main() {
    
    mkfifo("testpipe", 0666);

    int fd;
    char buffer[100];

    std::cout << "Enter strings to write to the pipe (type 'exit' to quit):\n";

    while (true) {
        std::cin.getline(buffer, 100);

        
        
        
        fd = open("testpipe", O_WRONLY);

        
        write(fd, buffer, strlen(buffer) + 1);

        
        close(fd);

        if (strcmp(buffer, "exit") == 0)
            break;

    }

    
    unlink("testpipe");

    return 0;
}
