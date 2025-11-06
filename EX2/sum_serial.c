#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>

long long sum( int long long n){
    long long s =0;
    for(long long i=1;i<=n;i++){
        s+=i;
        }
        return s;
}

int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }
    long long n = atoll(argv[1]);

    long long result = sum(n);

    printf("Result = %lld\n", result);
    return 0;
}