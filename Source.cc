#include "Source.h"

Define_Module(Source);

Source::~Source()
{
    cancelAndDelete(sendMessageEvent);
}

void Source::initialize()
{
    packetLimit = par("packetLimit");
    if (par("sendIaTime").doubleValue() <= 0 || par("blockBytes").intValue() <= 0)
        throw cRuntimeError("sendIaTime and blockBytes must be positive");
    sendMessageEvent = new cMessage("sendMessageEvent");
    if (packetLimit != 0)
        scheduleAt(par("startTime"), sendMessageEvent);
}

void Source::handleMessage(cMessage *msg)
{
    ASSERT(msg == sendMessageEvent);
    cPacket *job = new cPacket("embbBlock");
    job->setByteLength(par("blockBytes").intValue());
    send(job, "txPackets");
    generated++;
    if (packetLimit < 0 || generated < packetLimit) {
        double interval = par("sendIaTime");
        if (par("randomArrivals").boolValue())
            interval = exponential(interval);
        scheduleAt(simTime() + interval, sendMessageEvent);
    }
}

void Source::finish()
{
    recordScalar("generatedBlocks", generated);
}
