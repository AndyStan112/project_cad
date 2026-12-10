#include "Sink.h"

Define_Module(Sink);

void Sink::initialize()
{
    delays.resize(par("gateSize").intValue());
    lifetimeSignal = registerSignal("lifetime");
}

void Sink::handleMessage(cMessage *msg)
{
    // TODO URLLC: collect separate per-user delivery and latency statistics for rxUrllcPackets.
    if (msg->arrivedOn("rxUrllcPackets"))
        throw cRuntimeError("URLLC sink handling is not implemented");
    simtime_t lifetime = simTime() - msg->getCreationTime();
    int user = msg->getArrivalGate()->getIndex();
    delays.at(user).collect(lifetime.dbl());
    emit(lifetimeSignal, lifetime);
    received++;
    receivedBytes += check_and_cast<cPacket *>(msg)->getByteLength();
    delete msg;
}

void Sink::finish()
{
    recordScalar("receivedBlocks", received);
    recordScalar("throughputBps", simTime() > SIMTIME_ZERO ? 8.0 * receivedBytes / simTime().dbl() : 0);
    for (int i = 0; i < (int)delays.size(); i++) {
        std::string name = "user[" + std::to_string(i) + "].";
        recordScalar((name + "receivedBlocks").c_str(), delays[i].getCount());
        if (delays[i].getCount() > 0) {
            recordScalar((name + "meanDelay").c_str(), delays[i].getMean(), "s");
            recordScalar((name + "minDelay").c_str(), delays[i].getMin(), "s");
            recordScalar((name + "maxDelay").c_str(), delays[i].getMax(), "s");
        }
    }
}
