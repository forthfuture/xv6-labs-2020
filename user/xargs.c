#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/param.h"


void run(char* cmd, char* argv[]){
    if(fork()==0){
        exec(cmd,argv);
        fprintf(2,"exec %s failed\n",cmd);
        exit(1);
    }else{
        wait(0);
    }
}


void execute_line(char*line,int argc,char*argv[]){
    char *args[MAXARG];//args存放stdin的命令参数，MAXARG是最多允许传给 exec 的参数个数
    int argn=0;//辅助变量，指向args中下一个可以放参数的位置
    //去掉xargs这个字符串,先放xargs后面的命令参数，同时让argn指向下一个可以放参数的位置
    for(int i=1;i<argc;i++){
        args[argn++]=argv[i];
    }
    //再将stdin当前读取到的一行命令参数放到char*args[]中，下面代码将一行字符串拆解为一个一个参数（单词或者字符数组），以空格为分隔符，每个单词开头放入args[] ，遇到空格就添加截至符'\0'，因为二维数组单词之间是以0为分割的
    
    /*
    例如：line = "hello too";
    变为
    args[argn] = "hello";
    args[argn+1] = "too";
    args[argn+2] = 0;   
    
    */
    char* p=line;//辅助指针遍历line
    while (*p)
    {
        while (*p == ' ')//跳过开始的空格直到到第一个单词的开头。例如"   hello too"会跳过前面三个空格，直到p指向hello
            p++;

        if (*p == 0)//处理这种情况，line = "hello   ";如果没有这样代码，会继续向下执行，导致指向截至符时args[argn++] = p参数被赋予了一个空字符串
            break;

        args[argn++] = p;//记录当前参数的开头，然后argn++准备放下一个参数

        while (*p && *p != ' ')//只要当前字符不是 \0，也不是空格，就继续往后走
            p++;

        if (*p == ' ')//将空格改为截至符'\0'，这样就完成了一个参数的拆解
        {
            *p = 0;
            p++;
        }
    }

    args[argn] = 0;//让args最后一个元素为0，表示参数列表结束，这样exec函数就知道参数列表到哪里结束了
    run(argv[1],args);
}


int main(int argc,char*argv[]){
    if(argc<2){
        fprintf(2,"Usage: xargs command [args...]\n");
        exit(1);}
    char line[512];//将读取到的stdin放入这里
    int n =0;
    char c;
    //xargs是读取一行stdin执行一次，所以当读取到换行符时就执行一次execute_line函数
    while(read(0,&c,1)==1){
        if(c=='\n'){
            line[n]='\0';//转换为c语言字符串，C 语言里的字符串不是自带长度的，它靠最后的 '\0' 表示结束
            execute_line(line,argc,argv);
            n=0;//置0准备下一行的输入5647983热土136754892044444444444404040404444444444|
        }else{
            line[n++]=c;
        }
    }
    //最后一行没有换行符不会进入上面的if语句以及n置0，所以需要在这里再执行一次
    if(n>0){
        line[n]='\0';
        execute_line(line,argc,argv);
    }
    exit(0);
}