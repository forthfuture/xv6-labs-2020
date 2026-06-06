#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char*argv[]){
    int p2c[2]; //parent to child,p2c[0] for read, p2c[1] for write
    int c2p[2]; //child to parent,c2p[0] for read, c2p[1] for write
    pipe(p2c);
    pipe(c2p);
    if (fork()!=0){
        write(p2c[1],".",1);
        close(p2c[1]);
        char buf;//read from child one byte
        read(c2p[0],&buf,1);
        printf("%d: received pong\n",getpid());
        wait(0);
    }else{
        char buf;//read from parent one byte
        read(p2c[0],&buf,1);
        printf("%d: received ping\n",getpid());
        write(c2p[1],".",1);
        close(c2p[1]);
    }
    close(p2c[0]);
    close(c2p[0]);
    exit(0);
}