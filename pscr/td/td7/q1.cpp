#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main(){
    const int M = 5;
    int fd1[2];
    int p1 = pipe(fd)
    int fd2[2];
    int p2 = pipe(fd2)
    int f1 = fork()
    if !f1{
        close(fd1[1]);
        close(fd2[0])
        for(int i = 0; i < M; ++i){
            cout << "ping" << endl;
        }
    }
}