#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    int p1[2];
    int p2[2];
    pipe(p1);
    pipe(p2);
    if(fork() == 0){
        char buf1[1024]={0};
        close(p1[1]);
        close(p2[0]);
        read(p1[0],buf1,1024);
        printf("%d: received %s\n",getpid(),buf1);
        //close(p1[0]);
        write(p2[1],"pong",4);
       // close(p2[1]);
       exit(0);
    }else{
        char buf2[1024]={0};
        close(p1[0]);
        close(p2[1]);
        write(p1[1],"ping",4);
       // close(p1[1]);
        read(p2[0],buf2,1024);
        printf("%d: received %s\n",getpid(),buf2);
        exit(0);
    }
    exit(0);

}