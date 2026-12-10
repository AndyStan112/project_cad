#include "myQ.h"

Define_Module(MyQ);

MyQ::~MyQ()
{
    cancelAndDelete(endCycle);
}

void MyQ::initialize()
{
    queue.setName("embbQueue");
    inFlight.setName("inFlightOriginals");
    copies.setName("transmissionCopies");
    endCycle = new cMessage("endCycle");
    endCycle->setSchedulingPriority(-1);
    queueLengthSignal = registerSignal("queueLength");
    reportQueueLength();
}

void MyQ::reportQueueLength()
{
    emit(queueLengthSignal, queue.getLength());
    cMessage *qInfo = new cMessage("qInfo");
    qInfo->addPar("ql_info").setLongValue(queue.getLength());
    send(qInfo, "txInfo");
}

void MyQ::handleMessage(cMessage *msg)
{
    if (msg == endCycle) {
        // TODO URLLC: discard overwritten transmission copies and requeue their originals before new eMBB blocks.
        while (!inFlight.isEmpty()) {
            send(check_and_cast<cMessage *>(copies.pop()), "txPackets");
            delete inFlight.pop();
            completed++;
        }
    }
    else if (msg->arrivedOn("rxPackets")) {
        queue.insert(msg);
        accepted++;
    }
    else if (msg->arrivedOn("rxScheduling")) {
        int nrBlocks = msg->par("nrBlocks");
        if (nrBlocks < 0 || nrBlocks > queue.getLength() || endCycle->isScheduled())
            throw cRuntimeError("Invalid eMBB grant");
        for (int i = 0; i < nrBlocks; i++) {
            cMessage *block = check_and_cast<cMessage *>(queue.pop());
            inFlight.insert(block);
            copies.insert(block->dup());
        }
        if (nrBlocks > 0)
            scheduleAt(simTime() + par("schedulingPeriod"), endCycle);
        delete msg;
    }
    else {
        throw cRuntimeError("Unexpected message");
    }
    reportQueueLength();
}

void MyQ::finish()
{
    ASSERT(accepted == completed + queue.getLength() + inFlight.getLength());
    recordScalar("acceptedBlocks", accepted);
    recordScalar("completedBlocks", completed);
    recordScalar("queuedBlocks", queue.getLength());
    recordScalar("inFlightBlocks", inFlight.getLength());
}
