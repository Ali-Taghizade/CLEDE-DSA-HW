#ifndef PARSER
#define PARSER

#include <istream>
#include <ostream>
#include <string>
#include <vector>
#include <dispatcher.hpp>

class CommandParser{
    private:

    Dispatcher& dispatcher;

    static std::vector<std::string> tokenize(const std::string& line);
    static bool parseInt(const std::string& token, int& outVal);
    static bool parseBoolFlag(const std::string& token, bool& outVal);

    public:

    CommandParser(Dispatcher& dispatcher) : dispatcher(dispatcher){}

    void run(std::istream& in, std::ostream& out);
    void processLine(const std::string& line, std::ostream& out);
};

#endif
