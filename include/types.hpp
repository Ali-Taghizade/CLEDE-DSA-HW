#ifndef TYPES
#define TYPES

#include <string>
#include <vector>

// Vehicle availability states; enum class prevents accidental conversion to int
enum class VehicleState{
    Available, // The vehicle is free and ready for dispatch
    Busy       // The vehicle is currently assigned to a request
};

// Request categories supported by the dispatcher
enum class RequestType{
    Routine,   // Standard package delivery handled in FIFO order
    Emergency  // Urgent request prioritized by urgency level
};

// Lifecycle stages of a request from submission to completion
enum class RequestState{
    Pending,   // The request is waiting to be assigned to a vehicle
    Assigned,  // The request is currently assigned to a busy vehicle
    Completed, // The request has been delivered and finished
    Cancelled  // The request was cancelled before dispatch
};

// Package record stored in PackageBST
struct Package{
    std::string id;          // This is the unique package identifier
    std::string destination; // This is the target building vertex ID
    int activeRefCount = 0;  // This counts how many pending or assigned requests use this package
};

// Vehicle record stored in VehicleList
struct Vehicle{
    std::string id;                               // This is the unique vehicle identifier
    std::string currentVertex;                    // This stores the vehicle's current building vertex
    bool canRoutine = false;                      // This is true if the vehicle can take routine deliveries
    bool canEmergency = false;                    // This is true if the vehicle can take emergency calls
    VehicleState state = VehicleState::Available; // Every new vehicle starts as available
    std::string assignedRequestId;                // This holds the active request ID when the vehicle is busy
};

// Request record stored in RequestStore
struct Request{
    std::string id;                             // This is the unique request identifier
    RequestType type = RequestType::Routine;    // This shows whether the request is Routine or Emergency
    std::string destination;                    // This is the destination vertex ID
    std::string packageId;                      // This stores the package ID for routine requests
    int urgency = 0;                            // This stores the priority from 1 to 5 for emergencies
    int arrivalSeq = 0;                         // This records the arrival order for tie-breaking
    RequestState state = RequestState::Pending; // Every new request starts as pending
    std::string assignedVehicleId;              // This holds the ID of the assigned vehicle
};

// Output of a shortest-path query from CampusGraph
struct RouteResult{
    bool reachable = false;        // This is true if a path exists from source to destination
    int totalCost = 0;             // This holds the total travel cost along the shortest path
    std::vector<std::string> path; // This holds the ordered list of vertex IDs along the route
};

// Single chronological record stored in AuditLog
struct LogEntry{
    int eventNumber = 0;     // This is the increasing event sequence number
    std::string description; // This is the readable summary of what happened
};

// This converts a VehicleState enum into lowercase text for printing
inline std::string toString(VehicleState s){
    return (s == VehicleState::Available) ? "available" : "busy";
}

// This converts a RequestType enum into lowercase text for printing
inline std::string toString(RequestType t){
    return (t == RequestType::Routine) ? "routine" : "emergency";
}

// This converts a RequestState enum into lowercase text for printing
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
