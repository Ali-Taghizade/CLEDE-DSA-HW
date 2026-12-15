#ifndef DISPATCHER
#define DISPATCHER

#include <ostream>
#include <string>
#include <auditlog.hpp>
#include <emergencyheap.hpp>
#include <packagebst.hpp>
#include <requeststore.hpp>
#include <routinequeue.hpp>
#include <vehiclelist.hpp>
#include <graph.hpp>

// Central coordinator connecting the campus graph, entity stores, queues, and audit log
class Dispatcher{
    private:

    CampusGraph graph;
    PackageBST packages;
    VehicleList vehicles;
    RoutineQueue routineQueue;
    EmergencyHeap emergencyHeap;
    RequestStore requests;
    AuditLog auditLog;

    int nextEventNumber = 1;
    int nextArrivalSeq = 1;
    // Locks map topology edits (ADD_VERTEX/ADD_ROAD) once requests or dispatches begin
    bool mapLocked = false;

    static bool isValidId(const std::string& id);
    static std::string formatPath(const std::vector<std::string>& path);

    int nextEvent();
    void logAndPrintError(const std::string& msg, std::ostream& os);
    void logAndPrintOk(const std::string& msg, std::ostream& os);

    // Selects the eligible available vehicle with minimum shortest-path cost (tie-break: vehicle ID)
    bool findBestVehicle(const Request& req, std::string& outVehicleId, RouteResult& outRoute) const;

    public:

    Dispatcher() = default;

    void addVertex(const std::string& id, std::ostream& os);
    void addRoad(const std::string& u, const std::string& v, int weight, std::ostream& os);

    void addPackage(const std::string& id, const std::string& destination, std::ostream& os);
    void deletePackage(const std::string& id, std::ostream& os);

    void addVehicle(const std::string& id, const std::string& vertex,
                    bool canRoutine, bool canEmergency, std::ostream& os);
    void removeVehicle(const std::string& id, std::ostream& os);

    void addRoutineRequest(const std::string& reqId, const std::string& pkgId, std::ostream& os);
    void addEmergencyRequest(const std::string& reqId, const std::string& destination,
                             int urgency, std::ostream& os);

    void dispatch(std::ostream& os);
    void completeRequest(const std::string& reqId, std::ostream& os);
    void cancelRequest(const std::string& reqId, std::ostream& os);

    void showRequests(std::ostream& os);
    void showVehicles(std::ostream& os);
    void showPackages(std::ostream& os);
    void showRoute(const std::string& from, const std::string& to, std::ostream& os);
    void showLog(std::ostream& os);

    void recordError(const std::string& message, std::ostream& os);
};

#endif
