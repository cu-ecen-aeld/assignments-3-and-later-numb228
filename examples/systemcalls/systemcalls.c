#include "systemcalls.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

/**
 * @param cmd the command to execute with system()
 * @return true if the command in @param cmd was executed
 * successfully using the system() call, false if an error occurred,
 * either in invocation of the system() call, or if the command standard out
 * or standard error was redirected to a file.
 */
bool do_system(const char *cmd)
{
    /*
     * TODO  add your code here
     * Call the system() function with the command set in the cmd
     * and return a boolean true if the system() call completed with success
     * or false() if it returned a failure
    */
    int result = system(cmd);
    if (result == -1) {
        return false;
    }
    return true;
}

/**
* @param count - The number of variables passed to the function. The number of variables is store in count.
* @param ... - A list of char argument boxes.
* @return true if the command @param ... with arguments @param boxes was executed successfully
* using the execv() call, false if an error occurred, either in invocation of the fork or execv()
* command, or if a non-zero return value was returned by the command issued in @param boxes with
* arguments @param boxes.
*/
bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    for(i=0; i<count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;

    fflush(stdout);
    pid_t pid = fork();

    if (pid == -1) {
        va_end(args);
        return false;
    } else if (pid == 0) {
        execv(command[0], command);
        exit(EXIT_FAILURE);
    } else {
        int status;
        if (waitpid(pid, &status, 0) == -1) {
            va_end(args);
            return false;
        }
        va_end(args);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            return true;
        } else {
            return false;
        }
    }
}

/**
* @param outputfile - The full path to the file to write with command output.
* @param count - The number of variables passed to the function. The number of variables is store in count.
* @param ... - A list of char argument boxes.
* @return true if the command @param ... with arguments @param boxes was executed successfully
* using the execv() call, false if an error occurred, either in invocation of the fork or execv()
* command, or if a non-zero return value was returned by the command issued in @param boxes with
* arguments @param boxes.
*/
bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    for(i=0; i<count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;

    int fd = open(outputfile, O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if (fd < 0) {
        va_end(args);
        return false;
    }

    fflush(stdout);
    pid_t pid = fork();

    if (pid == -1) {
        close(fd);
        va_end(args);
        return false;
    } else if (pid == 0) {
        if (dup2(fd, 1) < 0) {
            exit(EXIT_FAILURE);
        }
        close(fd);
        execv(command[0], command);
        exit(EXIT_FAILURE);
    } else {
        close(fd);
        int status;
        if (waitpid(pid, &status, 0) == -1) {
            va_end(args);
            return false;
        }
        va_end(args);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            return true;
        } else {
            return false;
        }
    }
}
