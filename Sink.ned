simple Sink
{
    parameters:
        int gateSize;
        @display("i=block/sink");
        @signal[lifetime](type=simtime_t);
        @statistic[lifetime](unit=s; record=vector,mean,min,max; interpolationmode=none);
    gates:
        input rxPackets[gateSize];
        input rxUrllcPackets[gateSize];
}
