// Chase Gartner
// Internal Commands Interface

#ifndef INTERNAL_H
#define INTERNAL_H
#include <vector>
#include <string>
#include <unistd.h>
#include <iostream>
using namespace std;

#define DEBUG

class Internal{

public:
    // Constructor
    // initalize private variables    
    Internal(void);

    // Destructor
    ~Internal(void);
    
    // executeCommand
    // takes in the commands and the amount of tokens from main
    // and sends it to the correct function
    bool executeCommand(vector <string> &commands, int &tokens, string &response);
    
private:
    time_t startTime;
    int lineCount;
    vector <string> lastCom;

    // help
    // Passes contents from the help text file into a string
    bool help(string &response);

    // tishtime
    // Calculates the amount of time Tish has been running and returns a response to the main program
    bool tishtime( string &response );

    // pagesize
    // accesses sysconf variable and returns the system page size
    bool pagesize(string &response);

    // maxprocesses
    // accesses sysconf variable and returns the maximum amount of processes
    bool maxprocesses(string &response);

    // lines
    // accesses counter variable to send the total amount of lines entered during this session
    bool lines(string &response);

    // cwd
    // sends the current working directory of the given process id
    bool cwd(string &PID, string &response);

    // size
    // sends the size in bytes of the given process ID
    bool size(string &PID, string &response);

    // pstate
    // sends the current state of the given process ID
    bool pstate(string &PID, string &response);

    // parent
    // sends the parent PID of the given process ID
    bool parent(string &PID, string &response);

    // history
    // accesses history text file and sends the contents of it
    bool history(string &response);
};
#endif