#include <iostream>
#include <fstream>
#include <dispatcher.hpp>
#include <parser.hpp>
using namespace std;

// Entry point: runs interactive stdin mode (no args) or reads commands from a file (1 arg)
int main(int argc, char* argv[]){
    Dispatcher dispatcher;
    CommandParser parser(dispatcher);

    if(argc == 1){
        parser.run(cin, cout);
        return 0;
    }

    if(argc == 2){
        ifstream fin(argv[1]);
        if(!fin.is_open()){
            cerr << "ERROR: Could not open input file: " << argv[1] << "\n";
            return 1;
        }
        parser.run(fin, cout);
        return 0;
    }

    cerr << "Usage: " << argv[0] << " [input_file]\n";
    return 1;
}
