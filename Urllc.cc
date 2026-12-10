#include <omnetpp.h>

using namespace omnetpp;

class UrllcSource : public cSimpleModule
{
  protected:
    void initialize() override
    {
        // TODO URLLC: generate a smaller traffic load than eMBB and send fixed-size blocks to the URLLC queue.
    }
    void handleMessage(cMessage *msg) override
    {
        throw cRuntimeError("URLLC source is not implemented");
    }
};

Define_Module(UrllcSource);

class UrllcQueue : public cSimpleModule
{
    cQueue queue;

  protected:
    void initialize() override
    {
        queue.setName("urllcQueue");
        // TODO URLLC: enqueue arrivals, report queue lengths and transmit only the granted number of blocks.
    }
    void handleMessage(cMessage *msg) override
    {
        throw cRuntimeError("URLLC queue is not implemented");
    }
};

Define_Module(UrllcQueue);

class UrllcScheduler : public cSimpleModule
{
  protected:
    void initialize() override
    {
        // TODO URLLC: add a self-message timer at schedulingPeriod = 0.1 ms, including within an active eMBB cycle.
        // TODO URLLC: read URLLC queue reports and allocate free PRBs from the shared eMBB resource pool first.
        // TODO URLLC: when all PRBs are occupied, overwrite eMBB blocks and mark their retained originals for priority retransmission.
        // TODO URLLC: send grants, update shared PRB state, record delay statistics and cancel the timer on destruction.
    }
    void handleMessage(cMessage *msg) override
    {
        throw cRuntimeError("URLLC scheduler is not implemented");
    }
};

Define_Module(UrllcScheduler);
