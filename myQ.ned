simple MyQ
{
    parameters:
        double schedulingPeriod @unit(s) = default(1ms);
        @display("i=block/queue");
        @signal[queueLength](type=long);
        @statistic[queueLength](record=vector,timeavg,max; interpolationmode=sample-hold);
    gates:
        input rxScheduling;
        input rxPackets;
        output txPackets;
        output txInfo;
}
