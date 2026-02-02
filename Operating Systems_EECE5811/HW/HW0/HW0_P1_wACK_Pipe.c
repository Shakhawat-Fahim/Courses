#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>


int main(int argc, char *argv[])
{
    int fd[2]; 
    int ack[2];                     // File descriptors. fd[0]= for read end, fd[1]= write end.
    //Creating the Pipe
    if (pipe(fd)<0 || pipe(ack)<0) {
        fprintf(stderr, "Pipe creation failed");
        exit(1);
    }

    //Creating the child
    int cp = fork();
    
    if (cp<0) {
        
        fprintf(stderr, "fork creation failed\n");
        exit(1);
    } 
    
    else if (cp == 0) {  //executes only in the succesful child process
        
        //printf("hello, I am child (pid:%d)\n", (int) getpid());
        //while(1);
        // Conisdering the child process as a Consumer; Closing the write end the acknowledgment read end
        close(fd[1]);
        close(ack[0]);
        
        for (int i = 0; i < 5; i++) {
            int num;
            read(fd[0], &num, sizeof(num));   // blocks until producer writes
            printf("(%d)Consumer: %d\n", (int) getpid(), num);
             //fflush(stdout);
            write(ack[1],&num, sizeof (num)); 
        }
        close(fd[0]);
        close(ack[1]);
        exit(0);
    }

    else {
        close(fd[0]); // close read end
        close(ack[1]);
        for (int i = 1; i <= 5; i++) {
            printf("(%d)Producer: %d\n",(int) getpid(), i);
            //fflush(stdout);
            write(fd[1], &i, sizeof(i));
            read(ack[0], &i, sizeof(i)); 
        }

        close(fd[1]);
        close(ack[0]);
        wait(NULL);  // wait for consumer
    }
    return 0;
}