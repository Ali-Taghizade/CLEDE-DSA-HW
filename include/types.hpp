#ifndef TYPES
#define TYPES

#include <string>
#include <vector>

// Vehicle availability states; enum class avoids accidental conversion to int
enum class VehicleState{
    Available, // Vehicle is free and ready for dispatch
    Busy       // Vehicle is currently assigned to a request
};

// Request categories supported by the dispatcher
enum class RequestType{
    Routine,   // Standard package delivery handled in FIFO order
    Emergency  // Urgent request prioritized by urgency level
};

// Lifecycle stages of a request from submission to completion
enum class RequestState{
    Pending,   // Waiting to be assigned to a vehicle
    Assigned,  // Currently assigned to a busy vehicle
    Completed, // Delivered and finished
    Cancelled  // Cancelled before dispatch
};

// Package record stored in PackageBST
struct Package{
    std::string id;          // Unique package identifier
    std::string destination; // Target building vertex ID
    int activeRefCount = 0;  // Number of pending or assigned requests using this package
};

// Vehicle record stored in VehicleList
struct Vehicle{
    std::string id;                               // Unique vehicle identifier
    std::string currentVertex;                    // Current building vertex on the map
    bool canRoutine = false;                      // True if vehicle can take routine deliveries
    bool canEmergency = false;                    // True if vehicle can take emergency calls
    VehicleState state = VehicleState::Available; // Starts available when added
    std::string assignedRequestId;                // ID of the active request when busy
};

// Request record stored in RequestStore
struct Request{
    std::string id;                             // Unique request identifier
    RequestType type = RequestType::Routine;    // Routine or Emergency
    std::string destination;                    // Destination vertex ID
    std::string packageId;                      // Referenced package ID for routine requests
    int urgency = 0;                            // Priority from 1 to 5 for emergency requests
    int arrivalSeq = 0;                         // Global arrival counter used for tie-breaking
    RequestState state = RequestState::Pending; // Starts pending on submission
    std::string assignedVehicleId;              // ID of the vehicle assigned to this request
};

// Output of a shortest-path query from CampusGraph
struct RouteResult{
    bool reachable = false;        // True if a path exists from source to destination
    int totalCost = 0;             // Total travel weight along the shortest path
    std::vector<std::string> path; // Ordered list of vertex IDs along the route
};

// Single chronological record stored in AuditLog
struct LogEntry{
    int eventNumber = 0;     // Increasing event sequence number
    std::string description; // Human-readable summary of what happened
};

// Convert VehicleState enum to lowercase text for printing
inline std::string toString(VehicleState s){
    return (s == VehicleState::Available) ? "available" : "busy";
}

// Convert RequestType enum to lowercase text for printing
inline std::string toString(RequestType t){
    return (t == RequestType::Routine) ? "routine" : "emergency";
}

// Convert RequestState enum to lowercase text for printing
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
