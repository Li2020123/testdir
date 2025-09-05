#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <stdint.h>
static int host_is_little_endian(void){
    uint16_t x = 1;
    return *((uint8_t*)&x) == 1;
}
int main() {
    int fd[2];
    pipe(fd);//通过通道通信
    pid_t pid = fork();

    if (pid == 0) {
        // 子进程：写数据
        close(fd[0]); // 关闭读端
        char msg[] = "Hello from child!";
        write(fd[1], msg, strlen(msg)+1);
        close(fd[1]);
    } else {
        // 父进程：读数据
        close(fd[1]); // 关闭写端
        char buf[100];
        read(fd[0], buf, sizeof(buf));
        printf("Parent received: %s\n", buf);
        close(fd[0]);
    }

    return 0;
}