// Chase Gartner
// Main Tish file
// Takes in a command, sends it to the internal command file, if fails tries it as an external command
// Saves command in our history txt

#include <iostream>
#include <string>
#include "internal.h"
#include  <vector>
#include <fstream>
#include <sys/wait.h> 
#include <stdio.h>
#include <unistd.h>
#include <sstream>
using namespace std;

bool tokenizeCommands(string s, vector<string> &commands, int &tokens);
int commandDecider(int argc, char **argv, string &response);
bool externalCommand(vector<string> &commands, int &tokens);
bool h(string &response);
bool l(string &response);

// main
int main(int argc, char **argv) {
    bool running = true;
    string command, response;
    int tokens;
    Internal internal;
    fstream out("history.txt", ios_base::app); // ios_base::app -> appends to end of file

    if (argc > 1){
        commandDecider(argc, argv, response);
        cout << response;
        running = false;
    }

    while(running){
        tokens = 0;
        vector<string> commands;
        cout <<"TISH: ";
        getline(cin, command);
        if (command == "exit"){
            running = false;
        }
        else {
            if(tokenizeCommands(command, commands, tokens)){          
                if (internal.executeCommand(commands, tokens, response)){
                    cout << response;
                }
                else{
                    externalCommand(commands, tokens);
                }
                out << command << endl;
            }
        }
    }
    out.close();
    return 0;    
}

// commandDecider
// If there is more than 1 argument passed into main, this interprets the arguments and sends the correct response back to main
int commandDecider (int argc, char **argv, string &response) {
    char c;
    int i;
    while (--argc > 0 && (*++ argv)[0] == '-')
        while (c = *++ argv[0])
            switch (c) {
                case 'h':
                    if(h(response)){
                        break;
                        return 1;
                    }
            
                case 'l':
                    if(l(response)){
                        break;
                        return 1;
                    }
                    
                case 'i':{
                    vector <string> commands;
                    Internal internal;
                    if (argc > 1){
                        for (int j = 1; j < argc; ++j) {
                            if (argv[j] != nullptr){
                                commands.push_back(string(argv[j]));
                            }
                        }

                        if (internal.executeCommand(commands, argc, response)){}
                        else {externalCommand(commands, argc);}
                    }
                    break;
                    
                } 
                default:
                    printf ("Invalid option %c has been specified\n", c);
            }
    return 0;
}

// tokenizeCommands
// Takes in an entire string passed into the program and splits it by spaces (into tokens) so we can send a vector into the internal commands
// Keeps track of how many tokens we have
bool tokenizeCommands(string s, vector<string> &commands, int &tokens ){ 
    bool firstLetter = true;
    string temp;
    if (s != ""){
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] != ' ') {
                temp.push_back(s[i]);
            } else if (!temp.empty()) {
                commands.push_back(temp);
                temp.clear();
                ++tokens;
            }
        }

        if (!temp.empty()) {
            commands.push_back(temp);
            ++tokens;
        }
        return true;
    }
    return false;
}

// externalCommand
// if none of the arguments were internal commands we try it as an external command
// we create a new process w
bool externalCommand(vector<string> &commands, int &tokens){
    pid_t pid;
    
    // creates a copy of the current process
    pid = fork();
    if (pid < 0) { 
        fprintf(stderr, "Fork Failed"); 
        return 1;
    }
    else if (pid == 0) { 
        int n = commands.size();
        // allocate a new char double pointer that is 1 bigger than the size of commands vector so we can end it with a null pointer
        // null pointer lets execvp know when there is more arguments in the list
        char **argv = new char*[n+1];
        for (int i = 0; i < n; ++i) {
            // casts char* to commands[i].c_str since it is a const char* and execvp needs char*
            argv[i] = (char*)commands[i].c_str();  
        }
        argv[n] = nullptr;
        execvp(argv[0], argv);
        perror("execvp");
        _exit(1);
    }
    
    // wait until child process is done and then control is returned to parent
    wait(NULL);
    return true;
}

// h
// Sends the user a string on how to call tish
bool h(string &response) {
    response = "How to call Tish!\n\n";
    response +="To Run Tish: Make sure you are in the a directory with tish.o and then enter the command './tish'\n\n";
    response += "Tish contains the following flags:\n\n";
    response +="\t-h: Diplays how to call tish and gives a brief description of each flag(You are here currently)\n\tex: $ ./tish -h\n\n";
    response +="\t-l: Lists the valid flags for Tish with a brief discription\n\tex: $ ./tish -l\n\n";
    response +="\t-i: Allows the user to run an internal Tish command with a following argument\n\tex: $ ./tish -i tishtime\n\t    $ ./tish -i cwd <PID>\n\tTo get a listing of all internal commands run the following:\n\t    $ ./tish -i help";
    return true; 
}

// l
// Sends the user a string that lists the command flags for Tish
bool l(string &response){
    response = "Here is a listing of all the command flags for Tish: \n\n";
    response +="\t-h: Diplays how to call tish and gives a brief description of each flag(You are here currently)\n\tex: $ ./tish -h\n\n";
    response +="\t-l: Lists the valid flags for Tish with a brief discription\n\tex: $ ./tish -l\n\n";
    response +="\t-i: Allows the user to run an internal Tish command with a following argument\n\tex: $ ./tish -i tishtime\n\t    $ ./tish -i cwd <PID>";
    return true;
}