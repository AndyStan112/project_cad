module User
{
    parameters:
        double schedulingPeriod @unit(s) = default(1ms);
        @display("i=device/cellphone;bgb=420,240");
    gates:
        output txPackets;
        output txInfo;
        input rxScheduling;
        output txUrllcPackets;
        output txUrllcInfo;
        input rxUrllcScheduling;
    submodules:
        generator: Source { @display("p=80,60"); }
        myqq: MyQ {
            schedulingPeriod = parent.schedulingPeriod;
            @display("p=290,60");
        }
        urllcGenerator: UrllcSource { @display("p=80,180"); }
        urllcQueue: UrllcQueue { @display("p=290,180"); }
    connections:
        rxScheduling --> myqq.rxScheduling;
        generator.txPackets --> myqq.rxPackets;
        myqq.txPackets --> txPackets;
        myqq.txInfo --> txInfo;
        rxUrllcScheduling --> urllcQueue.rxScheduling;
        urllcGenerator.txPackets --> urllcQueue.rxPackets;
        urllcQueue.txPackets --> txUrllcPackets;
        urllcQueue.txInfo --> txUrllcInfo;
}
