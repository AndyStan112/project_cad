#pragma once
#include <omnetpp.h>
#include <vector>

using namespace omnetpp;

class Scheduler : public cSimpleModule
{
    cMessage *selfMsg = nullptr;
    std::vector<int> q;
    std::vector<int> prbOwners;
    int nextUser = 0;
    long allocatedBlocks = 0;
    simsignal_t allocatedSignal;

  public:
    ~Scheduler() override;

  protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void finish() override;
};
