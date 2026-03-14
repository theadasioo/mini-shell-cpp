#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main()
{
    // Main shell loop
    while (true)
    {
        cout << "myshell> ";
        cout.flush();

        // Read a full line from user input
        string line;
        if (!getline(cin, line))
            break;

        if (line.empty())
            continue;

        // Split the input line into arguments
        vector<string> tokens;
        istringstream iss(line);
        string token;

        while (iss >> token)
            tokens.push_back(token);

        if (tokens.empty())
            continue;

        if (tokens[0] == "exit")
            break;

        // Change directory
        if (tokens[0] == "cd")
        {
            if (tokens.size() < 2)
            {
                cerr << "cd: missing argument\n";
            }
            else
            {
                if (chdir(tokens[1].c_str()) != 0)
                    perror("cd");
            }
            continue;
        }

        // Prepare arguments for execvp
        vector<char*> argv;

        for (auto& t : tokens)
            argv.push_back(t.data());

        argv.push_back(nullptr);

        // Create a new process
        pid_t pid = fork();

        if (pid == 0)
        {
            // Child process
            execvp(argv[0], argv.data());

            perror("execvp");
            return 1;
        }
        else if (pid > 0)
        {
            int status;
            waitpid(pid, &status, 0);
        }
        else
        {
            perror("fork");
        }
    }

    return 0;
}