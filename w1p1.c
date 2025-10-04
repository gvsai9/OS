#include <stdio.h> //used for printf and perror
#include <stdlib.h> //used mainly for exit() and malloc()
#include <unistd.h> //Defines many POSIX operating system API functions such as fork(), exec(), getpid(), close(), and write()
#include <sys/types.h> //Defines data types used in system calls, like pid_t for process IDs, off_t for file sizes.
#include <sys/stat.h> //struct stat and the stat() system call.
#include <dirent.h> //opendir(), readdir(), and closedir().
#include <sys/wait.h> //the wait() system call.
#include <fcntl.h>  // <- needed for open() flags


int main(){
	pid_t pid;	//stores process id return by fork or getpid 
	int status; //normal variable to hold status of file when used wait()
	struct stat file_info; //Used with the stat() system call to retrieve metadata about a file such as size, permissions, ownership, and timestamps.
	DIR *dir; //A pointer to a directory stream Used by functions like opendir()
	struct dirent *entry; //pointer to directory entry
	
	pid = fork(); //creates copy of this process and returns a number to pid (-1 fork failed, 0 to child process and 0>(child id) to parent process)
	
	if (pid == 0) {
        // Child process
        printf("Child PID: %d\n", getpid());

        // Exec example: run ls -l
        char *args[] = {"ls", "-l", NULL};
        execvp("ls", args);
        perror("exec failed"); // Only runs if exec fails
        exit(1);
}
else if (pid>0) {
        // Parent process
        wait(&status);  // Wait for child to finish
        printf("Child exited with status %d\n", WEXITSTATUS(status));

        // Open a file and close it
        int fd = open("test.txt", O_CREAT | O_WRONLY, 0644);
        if (fd < 0) perror("open failed");
        else {
            write(fd, "Hello, UNIX!\n", 13);
            close(fd);
            printf("File test.txt created and closed.\n");
        }

        // Stat example
        struct stat st;
        if (stat("test.txt", &st) == 0) {
            printf("File size: %ld bytes\n", st.st_size);
        } else {
            perror("stat failed");
        }

        // Directory example
        dir = opendir(".");
        if (dir == NULL) perror("opendir failed");
        else {
            printf("Directory entries:\n");
            while ((entry = readdir(dir)) != NULL) {
                printf("%s\n", entry->d_name);
            }
            closedir(dir);
        }
    }
    else{
	
		perror("Fork failed"); //terminal shows this msg
		exit(1); //it terminates process and give status code ..in genral exit(pos number) menas failure ..exit(0) means success
	}
    return 0;


	
}
