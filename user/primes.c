#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
//要仔细处理端口，当管道的写端关闭，read才会返回0
void sieve(int pleft[2]){
    int q;
    
    if(read(pleft[0], &q, sizeof(q)) != sizeof(q)){//如果没有成功读到一个完整的 int，说明结束了，直接退出，否则会产生垃圾值
        
        close(pleft[0]);
        exit(0);
    }
    //先读取第一个数据，第一个数据是素数
    printf("prime %d\n",q);
    int pright[2];//创建新的管道，向下一个进程传递剩下未被筛掉的数
    pipe(pright);
    if(fork()==0){
        close(pleft[0]);//父进程的读端口，子进程不需要
        close(pright[1]);//父进程的写端子进程用不到，只用读
        sieve(pright);
    }
    else{
        //当前进程应该过滤数据
        int buf;
        while(read(pleft[0],&buf,sizeof(buf))){
            //用第一个素数过滤出剩下的数据
            if(buf % q!=0){
                //如果这个数不能被第一个素数整除，就把它写入新的管道
                write(pright[1],&buf,sizeof(buf));
            }

        }
        close(pright[1]);//写端口关闭，read才会返回0  
        close(pleft[0]);  
        wait(0);//等待后续子进程完成
        exit(0);
    }
}

int main(int argc,char*argb[]){
    int p[2];
    pipe(p);
    if(fork()==0){
        //第一个子进程从管道读取数据
        close(p[1]);//父进程的写端，子进程用不到
        sieve(p);
        exit(0);
    }else{
        //父进程创建最左边的管道，然后写入2到35
        close(p[0]);//父进程的读端，父进程用不到
        for(int i=2;i<=35;i++){
            write(p[1],&i,sizeof(i));
        }
        close(p[1]);
        wait(0);
        exit(0);
    }
    exit(0);
}