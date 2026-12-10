#include "Scheduler.h"
#include <algorithm>

Define_Module(Scheduler);

Scheduler::~Scheduler()
{
    cancelAndDelete(selfMsg);
}

void Scheduler::initialize()
{
    int users = par("gateSize");
    int channels = par("nrOfChannels");
    if (users <= 0 || channels <= 0 || par("schedulingPeriod").doubleValue() <= 0)
        throw cRuntimeError("Users, channels and schedulingPeriod must be positive");
    q.assign(users, 0);
    prbOwners.assign(channels, -1);
    allocatedSignal = registerSignal("allocatedBlocks");
    selfMsg = new cMessage("embbCycle");
    selfMsg->setSchedulingPriority(1);
    scheduleAt(simTime() + par("schedulingPeriod"), selfMsg);
}

void Scheduler::handleMessage(cMessage *msg)
{
    if (msg != selfMsg) {
        int user = msg->getArrivalGate()->getIndex();
        q.at(user) = msg->par("ql_info");
        delete msg;
        return;
    }

    std::fill(prbOwners.begin(), prbOwners.end(), -1);
    std::vector<int> nrBlocks(q.size(), 0);
    int used = 0;
    int emptyVisits = 0;
    while (used < (int)prbOwners.size() && emptyVisits < (int)q.size()) {
        int user = nextUser;
        nextUser = (nextUser + 1) % q.size();
        if (q[user] > 0) {
            q[user]--;
            nrBlocks[user]++;
            prbOwners[used++] = user;
            emptyVisits = 0;
        }
        else {
            emptyVisits++;
        }
    }
    // TODO URLLC: expose this cycle's PRB ownership to the URLLC scheduler and track overwritten eMBB blocks.
    for (int i = 0; i < (int)q.size(); i++) {
        if (nrBlocks[i] > 0) {
            cMessage *cmd = new cMessage("cmd");
            cmd->addPar("nrBlocks").setLongValue(nrBlocks[i]);
            send(cmd, "txScheduling", i);
        }
    }
    allocatedBlocks += used;
    emit(allocatedSignal, used);
    scheduleAt(simTime() + par("schedulingPeriod"), selfMsg);
}

void Scheduler::finish()
{
    recordScalar("totalAllocatedBlocks", allocatedBlocks);
}
