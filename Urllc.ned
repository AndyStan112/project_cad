simple UrllcSource
{
    parameters:
        @display("i=block/source");
    gates:
        output txPackets;
}

simple UrllcQueue
{
    parameters:
        @display("i=block/queue");
    gates:
        input rxPackets;
        input rxScheduling;
        output txPackets;
        output txInfo;
}

simple UrllcScheduler
{
    parameters:
        double schedulingPeriod @unit(s) = default(0.1ms);
        int gateSize;
        @display("i=block/dispatch");
    gates:
        input rxInfo[gateSize];
        output txScheduling[gateSize];
}
