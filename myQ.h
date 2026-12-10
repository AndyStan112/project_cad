#pragma once
#include <omnetpp.h>

using namespace omnetpp;

class MyQ : public cSimpleModule
{
    cQueue queue;
    cQueue inFlight;
    cQueue copies;
    cMessage *endCycle = nullptr;
    simsignal_t queueLengthSignal;
    long accepted = 0;
    long completed = 0;
    void reportQueueLength();

  public:
    ~MyQ() override;

  protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void finish() override;
};
