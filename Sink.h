#pragma once
#include <omnetpp.h>
#include <vector>

using namespace omnetpp;

class Sink : public cSimpleModule
{
    std::vector<cStdDev> delays;
    simsignal_t lifetimeSignal;
    long received = 0;
    long receivedBytes = 0;

  protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void finish() override;
};
