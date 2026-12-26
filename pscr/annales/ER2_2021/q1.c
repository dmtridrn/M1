void launchWC(int pipefdw, const char* path){
    if(!fork()){
        dup2(pipefdw, STDOUT_FILENO);
        execlp("wc","wc", "-l", path, NULL);
    }
}

int parseInt(int pipefdr){
    char buf[10];
    int n  = read(pipefdr, buff, 10);
    if (n<0) perror("read");
    return atoi(buf);
}

int main(int argc, char* argv){
    vector<int> readfc;
    int wc = 0;
    for(int i = 1; i<argc; i++){
        int pipefd[2];
        pipe(pipefd);
        launchWC(pipefd[1], argv[i]);
        readfc.push_back(pipefd[0]);
    }
    for(int i = 1; i<argc; i++){
        wc+=parseInt(readfc.pop_back());
    }
    for(int i = 1; i<argc; i++){
        wait(NULL);
    }
}