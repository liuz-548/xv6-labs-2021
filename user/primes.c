#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void child(int left[2]){
    close(left[1]);
    int num,primes;
    if(read(left[0],&primes,sizeof(int))==0){
        exit(0);
    }
    printf("prime %d\n",primes);
    int right[2];
    pipe(right);
    if(fork() == 0){ //fork之前关闭 否则会指数增长
        child(right);
    } 
    else{
            
            close(right[0]); //会浪费文件描述符  但是不会指数级增长
            while(read(left[0],&num,sizeof(int))>0){
                if(num % primes != 0)
                write(right[1],&num,sizeof(int));
                
            }
            close(right[1]);
            close(left[0]);
            wait(0);
            exit(0);
    }

}
int main(int argc,char* argv[]){
    int left[2];
    pipe(left);
    if(fork() == 0){
        child(left);

    }else{
        close(left[0]);
        for(int i = 2; i <=35;i++){
            write(left[1],&i,sizeof(int));
        }
        close(left[1]);
        wait(0);
    }
    exit(0);

}