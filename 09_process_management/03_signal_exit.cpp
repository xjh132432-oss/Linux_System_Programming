#include<unistd.h>
#include<iostream>
#include<csignal>
#include <sys/wait.h>

int main()
{
    pid_t pid1=fork();

    if(pid1==-1)
    {
        perror("fork failed");
        return 1;
    }
    else if(pid1==0){
        std::cout<<"child pid:"<<getpid()<<'\n';
        sleep(5);

        raise(SIGTERM);

        std::cout<<"Child finished\n";

        return 30;
    }
    else{
        int status;

        

        while (true)
        {   
            pid_t result=waitpid(pid1,&status,WNOHANG);

            if(result==0)
            {
                std::cout<<"Child is still running\n";

                sleep(1);
            }
            else if(result>0){
                if(WIFEXITED(status)){
                    std::cout<<"Child exit code:"
                        <<WEXITSTATUS(status)<<'\n';
                    break;
                }
                else if(WIFSIGNALED(status)){
                    
                    std::cout<<"signalend:"
                    <<WTERMSIG(status)<<'\n';

                    break;
                }
            }
            else{
                perror("wait failde");
                return 1;
            }
        }
        
    }


    return 0;
}