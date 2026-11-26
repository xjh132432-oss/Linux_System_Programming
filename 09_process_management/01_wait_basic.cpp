#include<fcntl.h>
#include<unistd.h>
#include<iostream>
#include <cstdio>

int main(){

    pid_t pid1=fork();
    if(pid1==-1)
    {
        std::cout<<"fork failed\n";
        return 1;
    }
    else if(pid1==0)
    {
        std::cout<<"pid:"<<getpid()<<'\n';
        sleep(2);
        return 10;
    }
    else{
        pid_t pid2=fork();
        if(pid2==-1)
        {
            std::cout<<"fork failed\n";
            return 1;
        }
        else if(pid2==0)
        {
            std::cout<<"pid:"<<getpid()<<'\n';
            sleep(2);
            return 20;
        }
        else{
            int status;
            pid_t result=waitpid(pid2,&status,0);
            if(result>0)
            {
                std::cout<<"ChildB reaped\n";
                if(WIFEXITED(status))
                {
                    std::cout<<"ChildB exit code:"
                        <<WEXITSTATUS(status)<<'\n';
                }
                else{
                    std::cout<<"wait failde\n";
                    return 1;
                }
            }
            else if(result == -1)
            {
                perror("waitpid failed");
                return 1;
            }

           result = wait(&status);

            if(result == -1)
            {
                perror("wait failed");
                return 1;
            }

            std::cout << "ChildA reaped\n";

            if(WIFEXITED(status))
            {
                std::cout << "ChildA exit code: "
                        << WEXITSTATUS(status) << '\n';
            }

        }
    }

    return 0;
}