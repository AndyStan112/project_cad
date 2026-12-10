simple Source
{
    parameters:
        double sendIaTime @unit(s) = default(0.2ms);
        double startTime @unit(s) = default(0s);
        bool randomArrivals = default(true);
        int blockBytes = default(1000);
        int packetLimit = default(-1);
        @display("i=block/source");
    gates:
        output txPackets;
}
