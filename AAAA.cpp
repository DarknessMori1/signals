#include <iostream>
#include <thread>
#include <chrono>
#include <signal.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <sys/wait.h>

using namespace std;

void signalHandler(int signum){
    cout << "Сигнал" << signum << "Обработан\n";
}

bool hasZombieArg(int argc, char* argv[]){
    for (int i = 1; i < argc; i++){
        if (string(argv[i]) == "--zombie"){
            return true;
        }
    }
    return false;
}


int main(int argc, char* argv[]) {
    
    struct sigaction sa;
    sa.sa_handler = signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;


    if(hasZombieArg(argc, argv)){
        pid_t child_pid = fork();
        if (child_pid == -1){
            cerr<<"ошибка";
            return 1;
        }
        else if (child_pid == 0){
            cout << "дочерний процесс  " << getpid() << "  заверш\n";
            exit (0);
        }
        else{
            cout<< "родительский процесс  " << getpid()
            << "дочерний  " << child_pid
            << "\n";

            this_thread::sleep_for(chrono::seconds(15));

        }
    }

    if (sigaction(SIGINT, &sa, nullptr) == -1){
        perror("Ошибка sigaction");
        return 1;
    }
    bool a = true;
    string str1;
    cin >> str1;
    cout << str1 << endl;

    if (a) {
        cout << "Hello world!!!" << endl;
    } else {
        
        cout << "AAAAAA!!!" << endl;
    }
    for (int i = 1; i <= 15; i++){
        cout << i << endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
    return 0;
}