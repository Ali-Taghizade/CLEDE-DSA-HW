#include <parser.hpp>
#include <sstream>
using namespace std;

// Splits a command line into whitespace-separated tokens
vector<string> CommandParser::tokenize(const string& line){
    vector<string> tokens;
    istringstream iss(line);
    string tok;
    while(iss >> tok) tokens.push_back(tok);
    return tokens;
}

// Strictly parses a full token as an integer (rejects trailing characters)
bool CommandParser::parseInt(const string& token, int& outVal){
    if(token.empty()) return false;
    istringstream iss(token);
    int val = 0;
    char extra = '\0';
    if(!(iss >> val) || (iss >> extra)) return false;
    outVal = val;
    return true;
}

// Parses boolean capability flags accepting 0/1, false/true, or no/yes
bool CommandParser::parseBoolFlag(const string& token, bool& outVal){
    if(token == "1" || token == "true" || token == "yes"){
        outVal = true;
        return true;
    }
    if(token == "0" || token == "false" || token == "no"){
        outVal = false;
        return true;
    }
    return false;
}

void CommandParser::run(istream& in, ostream& out){
    string line;
    while(getline(in, line)) processLine(line, out);
}

// Dispatches a single parsed command line; ignores empty lines and '#' comments
void CommandParser::processLine(const string& line, ostream& out){
    vector<string> tokens = tokenize(line);
    if(tokens.empty() || tokens[0][0] == '#') return;

    const string& cmd = tokens[0];

    if(cmd == "ADD_VERTEX"){
        if(tokens.size() != 2){
            dispatcher.recordError("Usage: ADD_VERTEX <vertexId>", out);
            return;
        }
        dispatcher.addVertex(tokens[1], out);
    }
    else if(cmd == "ADD_ROAD"){
        if(tokens.size() != 4){
            dispatcher.recordError("Usage: ADD_ROAD <uId> <vId> <weight>", out);
            return;
        }
        int weight = 0;
        if(!parseInt(tokens[3], weight)){
            dispatcher.recordError("Invalid integer weight: " + tokens[3], out);
            return;
        }
        dispatcher.addRoad(tokens[1], tokens[2], weight, out);
    }
    else if(cmd == "ADD_PACKAGE"){
        if(tokens.size() != 3){
            dispatcher.recordError("Usage: ADD_PACKAGE <packageId> <destination>", out);
            return;
        }
        dispatcher.addPackage(tokens[1], tokens[2], out);
    }
    else if(cmd == "DELETE_PACKAGE"){
        if(tokens.size() != 2){
            dispatcher.recordError("Usage: DELETE_PACKAGE <packageId>", out);
            return;
        }
        dispatcher.deletePackage(tokens[1], out);
    }
    else if(cmd == "ADD_VEHICLE"){
        if(tokens.size() != 5){
            dispatcher.recordError("Usage: ADD_VEHICLE <vehicleId> <vertex> <canRoutine:0|1> <canEmergency:0|1>", out);
            return;
        }
        bool canRoutine = false;
        bool canEmergency = false;
        if(!parseBoolFlag(tokens[3], canRoutine) || !parseBoolFlag(tokens[4], canEmergency)){
            dispatcher.recordError("Invalid capability flags for ADD_VEHICLE (use 0 or 1).", out);
            return;
        }
        dispatcher.addVehicle(tokens[1], tokens[2], canRoutine, canEmergency, out);
    }
    else if(cmd == "REMOVE_VEHICLE"){
        if(tokens.size() != 2){
            dispatcher.recordError("Usage: REMOVE_VEHICLE <vehicleId>", out);
            return;
        }
        dispatcher.removeVehicle(tokens[1], out);
    }
    else if(cmd == "ADD_ROUTINE"){
        if(tokens.size() != 3){
            dispatcher.recordError("Usage: ADD_ROUTINE <requestId> <packageId>", out);
            return;
        }
        dispatcher.addRoutineRequest(tokens[1], tokens[2], out);
    }
    else if(cmd == "ADD_EMERGENCY"){
        if(tokens.size() != 4){
            dispatcher.recordError("Usage: ADD_EMERGENCY <requestId> <destination> <urgency:1-5>", out);
            return;
        }
        int urgency = 0;
        if(!parseInt(tokens[3], urgency)){
            dispatcher.recordError("Invalid integer urgency: " + tokens[3], out);
            return;
        }
        dispatcher.addEmergencyRequest(tokens[1], tokens[2], urgency, out);
    }
    else if(cmd == "DISPATCH"){
        if(tokens.size() != 1){
            dispatcher.recordError("Usage: DISPATCH", out);
            return;
        }
        dispatcher.dispatch(out);
    }
    else if(cmd == "COMPLETE"){
        if(tokens.size() != 2){
            dispatcher.recordError("Usage: COMPLETE <requestId>", out);
            return;
        }
        dispatcher.completeRequest(tokens[1], out);
    }
    else if(cmd == "CANCEL"){
        if(tokens.size() != 2){
            dispatcher.recordError("Usage: CANCEL <requestId>", out);
            return;
        }
        dispatcher.cancelRequest(tokens[1], out);
    }
    else if(cmd == "SHOW_REQUESTS"){
        if(tokens.size() != 1){
            dispatcher.recordError("Usage: SHOW_REQUESTS", out);
            return;
        }
        dispatcher.showRequests(out);
    }
    else if(cmd == "SHOW_VEHICLES"){
        if(tokens.size() != 1){
            dispatcher.recordError("Usage: SHOW_VEHICLES", out);
            return;
        }
        dispatcher.showVehicles(out);
    }
    else if(cmd == "SHOW_PACKAGES"){
        if(tokens.size() != 1){
            dispatcher.recordError("Usage: SHOW_PACKAGES", out);
            return;
        }
        dispatcher.showPackages(out);
    }
    else if(cmd == "SHOW_ROUTE"){
        if(tokens.size() != 3){
            dispatcher.recordError("Usage: SHOW_ROUTE <fromVertex> <toVertex>", out);
            return;
        }
        dispatcher.showRoute(tokens[1], tokens[2], out);
    }
    else if(cmd == "SHOW_LOG"){
        if(tokens.size() != 1){
            dispatcher.recordError("Usage: SHOW_LOG", out);
            return;
        }
        dispatcher.showLog(out);
    }
    else dispatcher.recordError("Unknown command: " + cmd, out);
}
