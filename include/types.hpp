#ifndef TYPES
#define TYPES

#include <string>
#include <vector>

enum class VehicleState{
    Available,
    Busy
};

enum class RequestType{
    Routine,
    Emergency
};

enum class RequestState{
    Pending,
    Assigned,
    Completed,
    Cancelled
};

struct Package{
    std::string id;
    std::string destination;
    int activeRefCount = 0;
};

struct Vehicle{
    std::string id;
    std::string currentVertex;
    bool canRoutine = false;
    bool canEmergency = false;
    VehicleState state = VehicleState::Available;
    std::string assignedRequestId;
};

struct Request{
    std::string id;
    RequestType type = RequestType::Routine;
    std::string destination;
    std::string packageId;
    int urgency = 0;
    int arrivalSeq = 0;
    RequestState state = RequestState::Pending;
    std::string assignedVehicleId;
};

struct RouteResult{
    bool reachable = false;
    int totalCost = 0;
    std::vector<std::string> path;
};

struct LogEntry{
    int eventNumber = 0;
    std::string description;
};

inline std::string toString(VehicleState s){
    return (s == VehicleState::Available) ? "available" : "busy";
}

inline std::string toString(RequestType t){
    return (t == RequestType::Routine) ? "routine" : "emergency";
}

inline std::string toString(RequestState s){
    switch(s){
        case RequestState::Pending:   return "pending";
        case RequestState::Assigned:  return "assigned";
        case RequestState::Completed: return "completed";
        case RequestState::Cancelled: return "cancelled";
    }
    return "unknown";
}

#endif
