// Chase Gartner
// Internal Commands Implementation
// Contains all of the possible internal commands of Tish

#include "internal.h"
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fstream>
#include <sstream>
#include <iostream>

// Constructor
Internal::Internal(void){
    startTime = time(NULL);
    lineCount = 0;
}

// Destructor
Internal::~Internal(void){

}

// executeCommand
bool Internal::executeCommand(vector <string> &commands, int &tokens, string &response) {
    ++lineCount;
    if (commands[0] == "help"){
        lastCom = commands;
        return help(response);
    }
    else if (commands[0] == "tishtime"){
        lastCom = commands;
        return tishtime(response);
    }
    else if(commands[0] == "pagesize"){
        lastCom = commands;
        return pagesize(response);
    }
    else if(commands[0] == "lines"){
        lastCom = commands;
        return lines(response);
    }
    else if(commands[0] == "maxprocesses"){
        lastCom = commands;
        return maxprocesses(response);
    }
    else if(commands[0] == "lastcom"){
        if (lastCom.empty()){
            response = "No commands have been entered yet";
            return true;
        }
        --lineCount; // subtracts the line that will be reran
        return executeCommand(lastCom, tokens, response);
    }
    else if(commands[0] == "cwd"){
        lastCom = commands;
        return cwd(commands[1], response);
    }
    else if(commands[0] == "size"){
        lastCom = commands;
        return size(commands[1], response);
    }
    else if(commands[0] == "pstate"){
        lastCom = commands;
        return pstate(commands[1], response);
    }
    else if(commands[0] == "parent"){
        lastCom = commands;
        return parent(commands[1], response);
    }
    else if(commands[0] == "history"){
        lastCom = commands;
        return history(response);
    }
    lastCom = commands;
    return false;
}

// help
bool Internal::help(string &response){
    response = "WELCOME TO TISH\n\n";
    response +="HERE IS ALL OF THE INTERNAL COMMANDS FOR TISH:\n\n";
    response +="\thelp: Shows all of the internal commands of tish and examples of how to use them\n\n";
    response +="\texit: Exits Tish and returns you to the original terminal\n\n";
    response +="\ttishtime: Presents the amount of time in seconds that Tish has been running\n\n";
    response +="\tlines: Provides the amount of lines the user has enetered during the current session\n\n";
    response +="\tlastcom: Repeats the last command entered by the user\n\n";
    response +="\tmaxprocesses: Presents the maximum number of child processes\n\n";
    response +="\tpagesize: Presents the system page size\n\n";
    response +="\thistory: Presents a listing of all of the commands that have been entered on Tish\n\n";
    response +="\tcwd <PID>: Presents the current working directory of the given PID\n\tex: $ cwd 12345\n\n";
    response +="\tsize <PID>: Presents the size of the given PID in bytes\n\tex: $ size 12345\n\n";
    response +="\tpstate <PID>: Presents the current state of the given PID\n\tex: $ pstate 12345\n\n";
    response +="\tparent <PID>: Presents the parent PID of the given PID\n\tex: $ parent 12345\n\n";
    response +="ANY OTHER COMMAND ENTERED WILL BE PASSED AS AN EXTERNAL COMMAND\n";
    return true;
}

// tishtime
bool Internal::tishtime(string &response){
    time_t calledTime = time(NULL);
    response = "Tish has been running for " + to_string(calledTime-startTime) + " seconds";
    response +="\n";
    return true;
}

// pagesize
bool Internal::pagesize(string &response){
    long pages = sysconf(_SC_PAGE_SIZE);
    response = to_string(pages);
    response += "\n";
    return true;
}
// maxprocesses
bool Internal::maxprocesses(string &response){
    long maxprocesses = sysconf(_SC_CHILD_MAX);
    response = (to_string(maxprocesses) + " processes");
    response += "\n";
    return true;
}

// lines
bool Internal::lines(string &response){
    if (lineCount == 1){
        response = to_string(lineCount) + " line has been entered during this session";
    }
    else {
        response = to_string(lineCount) + " lines have been entered during this session";
    }
    response += "\n";
    return true;
}

// cwd
bool Internal::cwd(string &PID, string &response) {
    struct stat sb;
    char buf[100];
    ssize_t nbytes, bufsiz;
    string path = "/proc/" + PID + "/cwd";

    if (lstat(path.c_str(), &sb) == -1) {
        perror("lstat");
        return false;
    }

    bufsiz = PATH_MAX;

    nbytes = readlink(path.c_str(), buf, bufsiz);
        if (nbytes == -1) {
            perror("readlink");
            return false;
        }

    response = string(buf);
    response += "\n";
    return true;
}

// size
bool Internal::size(string &PID, string &response) {
    string path = "/proc/" + PID + "/status";
    ifstream file(path);
    if (!file) {
        perror("open status");
        return false;
    }

    string line;
    string vmSize;

    while(getline(file, line)) {
        if (line.rfind("VmSize:", 0) == 0) {
            stringstream s(line);
            string identifier, unit;
            size_t val;
            s >> identifier >> val >> unit;
            vmSize = to_string(val) + " " + unit;
        }
    }
    response = vmSize;
    response += "\n";
    return true;
}

// pstate
bool Internal::pstate(string &PID, string &response){
    string path = "/proc/" + PID + "/status";
    ifstream file(path);
    if (!file) {
        perror("open status");
        return false;
    }

    string line;
    string state;

    while(getline(file, line)) {
        if (line.rfind("State:", 0) == 0) {
            stringstream s(line);
            string identifier, meaning;
            s >> identifier >> state >> meaning;
            state = state +  " " + meaning;
        }
    }
    response = state;
    response += "\n";
    return true; 
}

// parent
bool Internal::parent(string &PID, string &response){
    string path = "/proc/" + PID + "/status";
    ifstream file(path);
    if (!file) {
        perror("open status");
        return false;
    }

    string line;
    string ppid;

    while(getline(file, line)) {
        if (line.rfind("PPid:", 0) == 0) {
            stringstream s(line);
            string identifier;
            int val;
            s >> identifier >> val;
            ppid = to_string(val);
        }
    }
    response = ppid;
    response += "\n";
    return true;
}

// history
bool Internal::history(string & response){
    ifstream file("history.txt");
    ostringstream temp;

    if (!file) {
        perror("open status");
        return false;
    }
    
    temp << file.rdbuf();
    response = temp.str();
    file.close();
    return true;
}