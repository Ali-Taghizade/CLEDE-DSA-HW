#ifndef TYPES
#define TYPES

#include <string>
#include <vector>

// Availability state of a vehicle; enum class prevents accidental int conversion
enum class VehicleState{
    Available,
    Busy
};

// Category of a service request
enum class RequestType{
    Routine,
    Emergency
};

// Lifecycle state of a request from creation to finish or cancellation
enum class RequestState{
    Pending,
    Assigned,
    Completed,
    Cancelled
};

// Package record stored in the BST; activeRefCount blocks deletion while used by an active request
struct Package{
    std::string id;
    std::string destination;
    int activeRefCount = 0;
};

// Vehicle record stored in the vehicle roster list
struct Vehicle{
    std::string id;
    std::string currentVertex;
    bool canRoutine = false;
    bool canEmergency = false;
    VehicleState state = VehicleState::Available;
    std::string assignedRequestId;
};

// Request record stored in the central request store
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

// Shortest-path query result returned by the campus graph
struct RouteResult{
    bool reachable = false;
    int totalCost = 0;
    std::vector<std::string> path;
};

// Single event record stored in the audit log
struct LogEntry{
    int eventNumber = 0;
    std::string description;
};

// Inline helpers to format enum values as readable strings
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
