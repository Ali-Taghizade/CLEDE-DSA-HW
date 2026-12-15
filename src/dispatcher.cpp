#include <dispatcher.hpp>
#include <cctype>
#include <vector>
using namespace std;

// Validates IDs: non-empty and restricted to alphanumeric characters, '_', and '-'
bool Dispatcher::isValidId(const string& id){
    if(id.empty()) return false;
    for(char c : id){
        unsigned char uc = (unsigned char)c;
        if(!isalnum(uc) && c != '_' && c != '-') return false;
    }
    return true;
}

string Dispatcher::formatPath(const vector<string>& path){
    string out;
    for(int i = 0; i < (int)path.size(); i++){
        if(i > 0) out += "-";
        out += path[i];
    }
    return out;
}

int Dispatcher::nextEvent(){
    return nextEventNumber++;
}

// Appends an error event to AuditLog and prints it to output
void Dispatcher::logAndPrintError(const string& msg, ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, "ERROR: " + msg);
    os << "ERROR: " << msg << "\n";
}

// Appends a success event to AuditLog and prints it to output
void Dispatcher::logAndPrintOk(const string& msg, ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, msg);
    os << "OK: " << msg << "\n";
}

void Dispatcher::recordError(const string& message, ostream& os){
    logAndPrintError(message, os);
}

void Dispatcher::addVertex(const string& id, ostream& os){
    if(mapLocked){
        logAndPrintError("Map is static and cannot be modified after requests/dispatch begin.", os);
        return;
    }
    if(!isValidId(id)){
        logAndPrintError("Invalid vertex ID: " + id, os);
        return;
    }
    string err;
    if(!graph.addVertex(id, err)){
        logAndPrintError(err, os);
        return;
    }
    logAndPrintOk("Added vertex " + id, os);
}

void Dispatcher::addRoad(const string& u, const string& v, int weight, ostream& os){
    if(mapLocked){
        logAndPrintError("Map is static and cannot be modified after requests/dispatch begin.", os);
        return;
    }
    string err;
    if(!graph.addRoad(u, v, weight, err)){
        logAndPrintError(err, os);
        return;
    }
    logAndPrintOk("Added road " + u + "-" + v + " (cost " + to_string(weight) + ")", os);
}

void Dispatcher::addPackage(const string& id, const string& destination, ostream& os){
    if(!isValidId(id)){
        logAndPrintError("Invalid package ID: " + id, os);
        return;
    }
    if(!graph.hasVertex(destination)){
        logAndPrintError("Unknown destination vertex for package " + id + ": " + destination, os);
        return;
    }
    Package pkg;
    pkg.id = id;
    pkg.destination = destination;
    pkg.activeRefCount = 0;

    if(!packages.insert(pkg)){
        logAndPrintError("Duplicate package ID: " + id, os);
        return;
    }
    logAndPrintOk("Added package " + id + " (dest " + destination + ")", os);
}

// Deletes a package only if no pending or assigned request still references it
void Dispatcher::deletePackage(const string& id, ostream& os){
    Package* pkg = packages.find(id);
    if(pkg == nullptr){
        logAndPrintError("Package not found: " + id, os);
        return;
    }
    if(pkg->activeRefCount > 0){
        logAndPrintError("Cannot delete package " + id + ": referenced by a pending or assigned request.", os);
        return;
    }
    packages.remove(id);
    logAndPrintOk("Deleted package " + id, os);
}

void Dispatcher::addVehicle(const string& id, const string& vertex,
                            bool canRoutine, bool canEmergency, ostream& os){
    if(!isValidId(id)){
        logAndPrintError("Invalid vehicle ID: " + id, os);
        return;
    }
    if(!graph.hasVertex(vertex)){
        logAndPrintError("Unknown starting vertex for vehicle " + id + ": " + vertex, os);
        return;
    }
    if(!canRoutine && !canEmergency){
        logAndPrintError("Vehicle " + id + " must support routine and/or emergency work.", os);
        return;
    }

    Vehicle v;
    v.id = id;
    v.currentVertex = vertex;
    v.canRoutine = canRoutine;
    v.canEmergency = canEmergency;
    v.state = VehicleState::Available;

    if(!vehicles.insert(v)){
        logAndPrintError("Duplicate vehicle ID: " + id, os);
        return;
    }
    logAndPrintOk("Added vehicle " + id + " at " + vertex, os);
}

void Dispatcher::removeVehicle(const string& id, ostream& os){
    Vehicle* v = vehicles.find(id);
    if(v == nullptr){
        logAndPrintError("Vehicle not found: " + id, os);
        return;
    }
    if(v->state == VehicleState::Busy){
        logAndPrintError("Cannot remove busy vehicle: " + id, os);
        return;
    }
    vehicles.remove(id);
    logAndPrintOk("Removed vehicle " + id, os);
}

void Dispatcher::addRoutineRequest(const string& reqId, const string& pkgId, ostream& os){
    if(!isValidId(reqId)){
        logAndPrintError("Invalid request ID: " + reqId, os);
        return;
    }
    if(requests.find(reqId) != nullptr){
        logAndPrintError("Duplicate request ID: " + reqId, os);
        return;
    }
    Package* pkg = packages.find(pkgId);
    if(pkg == nullptr){
        logAndPrintError("Unknown package ID for routine request " + reqId + ": " + pkgId, os);
        return;
    }

    mapLocked = true;

    Request req;
    req.id = reqId;
    req.type = RequestType::Routine;
    req.destination = pkg->destination;
    req.packageId = pkgId;
    req.urgency = 0;
    req.arrivalSeq = nextArrivalSeq++;
    req.state = RequestState::Pending;

    requests.insert(req);
    routineQueue.enqueue(reqId);
    pkg->activeRefCount++;

    logAndPrintOk("Submitted routine request " + reqId + " (pkg " + pkgId + ", dest " + req.destination + ")", os);
}

void Dispatcher::addEmergencyRequest(const string& reqId, const string& destination,
                                     int urgency, ostream& os){
    if(!isValidId(reqId)){
        logAndPrintError("Invalid request ID: " + reqId, os);
        return;
    }
    if(requests.find(reqId) != nullptr){
        logAndPrintError("Duplicate request ID: " + reqId, os);
        return;
    }
    if(!graph.hasVertex(destination)){
        logAndPrintError("Unknown destination vertex for emergency " + reqId + ": " + destination, os);
        return;
    }
    if(urgency < 1 || urgency > 5){
        logAndPrintError("Emergency urgency must be between 1 and 5.", os);
        return;
    }

    mapLocked = true;

    Request req;
    req.id = reqId;
    req.type = RequestType::Emergency;
    req.destination = destination;
    req.urgency = urgency;
    req.arrivalSeq = nextArrivalSeq++;
    req.state = RequestState::Pending;

    requests.insert(req);
    emergencyHeap.push(reqId, urgency, req.arrivalSeq);

    logAndPrintOk("Submitted emergency request " + reqId + " (dest " + destination +
                  ", urgency " + to_string(urgency) + ")", os);
}

// Finds the available, capable vehicle with the shortest reachable route (ties broken by vehicle ID)
bool Dispatcher::findBestVehicle(const Request& req, string& outVehicleId, RouteResult& outRoute) const{
    bool found = false;
    string bestVehicleId;
    RouteResult bestRoute;

    const VehicleList::Node* curr = vehicles.head();
    while(curr != nullptr){
        const Vehicle& v = curr->data;
        bool eligible = (v.state == VehicleState::Available) &&
                        ((req.type == RequestType::Emergency && v.canEmergency) ||
                         (req.type == RequestType::Routine && v.canRoutine));
        if(eligible){
            RouteResult route = graph.shortestPath(v.currentVertex, req.destination);
            if(route.reachable){
                if(!found ||
                   route.totalCost < bestRoute.totalCost ||
                   (route.totalCost == bestRoute.totalCost && v.id < bestVehicleId)){
                    found = true;
                    bestVehicleId = v.id;
                    bestRoute = route;
                }
            }
        }
        curr = curr->next;
    }

    if(found){
        outVehicleId = bestVehicleId;
        outRoute = bestRoute;
    }
    return found;
}

// Dispatches one pending request: checks emergencies by priority first, then routine requests in FIFO order.
// Unserviceable requests are temporarily skipped and restored without losing their relative order.
void Dispatcher::dispatch(ostream& os){
    mapLocked = true;

    vector<EmergencyEntry> skippedEmergencies;
    EmergencyEntry entry;
    bool assigned = false;
    string chosenReqId;
    string chosenVehicleId;
    RouteResult chosenRoute;

    while(emergencyHeap.pop(entry)){
        Request* req = requests.find(entry.requestId);
        if(req == nullptr || req->state != RequestState::Pending) continue;
        if(findBestVehicle(*req, chosenVehicleId, chosenRoute)){
            chosenReqId = req->id;
            assigned = true;
            break;
        }
        skippedEmergencies.push_back(entry);
    }

    for(int i = 0; i < (int)skippedEmergencies.size(); i++){
        emergencyHeap.push(skippedEmergencies[i]);
    }

    if(!assigned){
        const RoutineQueue::Node* curr = routineQueue.head();
        while(curr != nullptr){
            Request* req = requests.find(curr->requestId);
            if(req != nullptr && req->state == RequestState::Pending){
                if(findBestVehicle(*req, chosenVehicleId, chosenRoute)){
                    chosenReqId = req->id;
                    assigned = true;
                    break;
                }
            }
            curr = curr->next;
        }
        if(assigned) routineQueue.removeById(chosenReqId);
    }

    if(!assigned){
        logAndPrintOk("DISPATCH: No assignment possible.", os);
        return;
    }

    Request* req = requests.find(chosenReqId);
    req->state = RequestState::Assigned;
    req->assignedVehicleId = chosenVehicleId;
    vehicles.updateStatus(chosenVehicleId, VehicleState::Busy, chosenReqId);

    string msg = "DISPATCH: Assigned " + chosenReqId + " to " + chosenVehicleId +
                 " | route=" + formatPath(chosenRoute.path) +
                 " | cost=" + to_string(chosenRoute.totalCost);
    logAndPrintOk(msg, os);
}

// Completes an assigned request, frees the vehicle at the destination, and decrements package ref-count
void Dispatcher::completeRequest(const string& reqId, ostream& os){
    Request* req = requests.find(reqId);
    if(req == nullptr){
        logAndPrintError("Request not found: " + reqId, os);
        return;
    }
    if(req->state != RequestState::Assigned){
        logAndPrintError("Cannot complete request " + reqId + ": current state is " + toString(req->state) + ".", os);
        return;
    }

    string vehicleId = req->assignedVehicleId;
    req->state = RequestState::Completed;
    vehicles.updateLocation(vehicleId, req->destination);
    vehicles.updateStatus(vehicleId, VehicleState::Available, "");

    if(req->type == RequestType::Routine){
        Package* pkg = packages.find(req->packageId);
        if(pkg != nullptr && pkg->activeRefCount > 0) pkg->activeRefCount--;
    }

    logAndPrintOk("COMPLETE: Request " + reqId + " completed; vehicle " + vehicleId +
                  " is now available at " + req->destination, os);
}

// Cancels a pending request, removes it from its queue/heap, and updates its state
void Dispatcher::cancelRequest(const string& reqId, ostream& os){
    Request* req = requests.find(reqId);
    if(req == nullptr){
        logAndPrintError("Request not found: " + reqId, os);
        return;
    }
    if(req->state != RequestState::Pending){
        logAndPrintError("Cannot cancel request " + reqId + ": only pending requests can be cancelled (current state is " +
                         toString(req->state) + ").", os);
        return;
    }

    if(req->type == RequestType::Routine){
        routineQueue.removeById(reqId);
        Package* pkg = packages.find(req->packageId);
        if(pkg != nullptr && pkg->activeRefCount > 0) pkg->activeRefCount--;
    }
    else{
        emergencyHeap.removeById(reqId);
    }

    req->state = RequestState::Cancelled;
    logAndPrintOk("CANCEL: Request " + reqId + " cancelled.", os);
}

void Dispatcher::showRequests(ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, "SHOW_REQUESTS");
    requests.printAll(os);
}

void Dispatcher::showVehicles(ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, "SHOW_VEHICLES");
    vehicles.printAll(os);
}

void Dispatcher::showPackages(ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, "SHOW_PACKAGES");
    packages.printInOrder(os);
}

void Dispatcher::showRoute(const string& from, const string& to, ostream& os){
    if(!graph.hasVertex(from)){
        logAndPrintError("Unknown source vertex: " + from, os);
        return;
    }
    if(!graph.hasVertex(to)){
        logAndPrintError("Unknown destination vertex: " + to, os);
        return;
    }

    RouteResult res = graph.shortestPath(from, to);
    if(!res.reachable){
        logAndPrintOk("ROUTE " + from + "->" + to + ": unreachable", os);
        return;
    }
    logAndPrintOk("ROUTE " + from + "->" + to + ": " + formatPath(res.path) +
                  " (cost " + to_string(res.totalCost) + ")", os);
}

void Dispatcher::showLog(ostream& os){
    int ev = nextEvent();
    auditLog.append(ev, "SHOW_LOG");
    auditLog.print(os);
}
