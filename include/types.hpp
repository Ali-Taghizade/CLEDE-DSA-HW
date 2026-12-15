#ifndef TYPES
#define TYPES

#include <string>
#include <vector>

// Current availability state of a campus vehicle (type-safe enum class)
enum class VehicleState{
    Available,
    Busy
};

// Category of a delivery/service request
enum class RequestType{
    Routine,
    Emergency
};

// Lifecycle state of a request from submission to completion or cancellation
enum class RequestState{
    Pending,
    Assigned,
    Completed,
    Cancelled
};

// Package stored in PackageBST; activeRefCount blocks deletion while referenced by active requests
struct Package{
    std::string id;
    std::string destination;
    int activeRefCount = 0;
};

// Campus service vehicle stored in VehicleList
struct Vehicle{
    std::string id;
    std::string currentVertex;
    bool canRoutine = false;
    bool canEmergency = false;
    VehicleState state = VehicleState::Available;
    std::string assignedRequestId;
};

// Delivery or emergency request stored in RequestStore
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

// Shortest-path query output returned by CampusGraph::shortestPath
struct RouteResult{
    bool reachable = false;
    int totalCost = 0;
    std::vector<std::string> path;
};

// Single chronological event entry stored in AuditLog
struct LogEntry{
    int eventNumber = 0;
    std::string description;
};

// Inline string-conversion helpers for enum values (header-only to avoid ODR violations)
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
