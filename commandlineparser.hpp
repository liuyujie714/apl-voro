#ifndef COMMANDLINEPARSER_HPP
#define COMMANDLINEPARSER_HPP

#include <string>
#include <vector>
#include <map>
using namespace std;

class CommandLineParser
{
public:
    CommandLineParser(int argc_, char * argv_[],bool switches_on_=false);
    string get_arg(int i);
    string get_arg(string s);
    void print_help();

private:
    unsigned long argc;
    vector<string> argv;
    bool switches_on;
    map<string,string> switch_map;
};

#endif // COMMANDLINEPARSER_HPP
