#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// path是当前路径，target是目标文件名字
void find(char *path, char *target)
{
    char buf[512], *p; // 用来拼接路径中的目录项，*p指向buf中准备放文件名的位置
    int fd;            // 存放文件描述符
    struct dirent de;  // de is the directory entry
    struct stat st;    // st is the stat structure of the file
    if ((fd = open(path, 0)) < 0)
    { // 只读打开当前路径，打开失败返回负数
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }
    if (fstat(fd, &st) < 0)
    { // 获取当前路径文件信息，根据已经打开的文件描述符，获取文件信息存入st
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }
    // 核心
    switch (st.type)
    {
    case T_FILE:
        // 如果当前path是普通文件，看是不是目标文件，看
        if (strcmp(path + strlen(path) - strlen(target), target) == 0)
        { // 找到 path 最后 strlen(target) 个字符的起始位置
            printf("%s\n", path);
            
        }
        break;
    case T_DIR:
        if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
        { // strlen(path) + 1是路径加上一个/，DIRSIZ是一个文件名的最大长度，+1是字符串结束符\0，如果超过buf的大小，就说明路径太长了，无法处理
            fprintf(2, "find: path too long\n");
            break;
        }
        else
        {
            strcpy(buf, path);     // 把当前路径复制到buf中
            p = buf + strlen(buf); // 将p指向字符串路径末尾然后添加/
            *p++ = '/';            // 是先写入/，再将p指向下一个位置
            while (read(fd, &de, sizeof(de)) == sizeof(de))
            { // 循环读取目录项，每次读取一个从存入到de中，如果读取到的字节数刚好等于一个目录项的大小索命成功读取完整目录。同时每次读取offset都会自动增加，指向下一个目录项
                if (de.inum == 0)
                { // 如果目录项的inum为0，说明这个目录项无效
                    continue;
                }
                memmove(p, de.name, DIRSIZ); // 把目录项的名字复制到p指向的位置，也就是路径末尾；de.num是一个固定长度的字符串，如果目录项的名字不足DIRSIZ个字符，剩余部分会被填充为0，所以我们可以直接复制DIRSIZ个字节
                p[DIRSIZ] = 0;               // 在目录名后面手动添加字符串结束符\0才会成为合法字符串
                // 每轮循环都会覆盖 p 后面的内容，所以 buf 会不断变成当前目录下不同孩子的路径
                if (stat(buf, &st) < 0)
                {
                    fprintf(2, "find: cannot stat %s\n", buf);
                    continue;
                }
                if (strcmp(buf + strlen(buf) - 2, "/.") != 0 && strcmp(buf + strlen(buf) - 3, "/..") != 0)
                {
                    find(buf, target); // 如果当前目录项是一个目录，并且不是当前目录.和父目录..，就继续递归调用find函数查找下一级目录
                }
            }
            break;
        }
        
    }
    close(fd);
}

int main(int argc, char *argv[])
{
    // find . b，至少要三个，find 路径，文件名。
    if (argc != 3)
    {
        exit(0);
    }
    char target[512]; // target用于存储目标文件名字，并且要处理成/文件名的形式，用于在find比较重看path最后一段是不是target
    target[0] = '/';
    strcpy(target + 1, argv[2]);
    find(argv[1], target); // 先传入第一级
    exit(0);
}