simple Scheduler
{
    parameters:
        double schedulingPeriod @unit(s) = default(1ms);
        int gateSize;
        int nrOfChannels = default(30);
        @display("i=block/dispatch");
        @signal[allocatedBlocks](type=long);
        @statistic[allocatedBlocks](record=vector,mean,max);
    gates:
        output txScheduling[gateSize];
        input rxInfo[gateSize];
}
