#pragma once
#include <omnetpp.h>

using namespace omnetpp;

class Source : public cSimpleModule
{
    cMessage *sendMessageEvent = nullptr;
    long generated = 0;
    long packetLimit = -1;

  public:
    ~Source() override;

  protected:
    void initialize() override;
    void handleMessage(cMessage *msg) override;
    void finish() override;
};
