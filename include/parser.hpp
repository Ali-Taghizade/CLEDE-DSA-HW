#ifndef PARSER
#define PARSER

#include <istream>
#include <ostream>
#include <string>
#include <vector>
#include <dispatcher.hpp>

// Line-oriented command parser that validates syntax and delegates actions to Dispatcher
class CommandParser{
    private:

    Dispatcher& dispatcher;

    static std::vector<std::string> tokenize(const std::string& line);
    static bool parseInt(const std::string& token, int& outVal);
    static bool parseBoolFlag(const std::string& token, bool& outVal);

    public:

    CommandParser(Dispatcher& dispatcher) : dispatcher(dispatcher){}

    // Reads and processes commands from an input stream until EOF
    void run(std::istream& in, std::ostream& out);
    // Parses and executes a single command line (ignores blanks and '#' comments)
    void processLine(const std::string& line, std::ostream& out);
};

#endif
