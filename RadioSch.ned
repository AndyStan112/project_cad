network RadioSch5G
{
    parameters:
        int usersCount = default(3);
        int nrOfChannels = default(30);
        double schedulingPeriod @unit(s) = default(1ms);
        @display("bgb=700,420");
    submodules:
        scheduler: Scheduler {
            gateSize = parent.usersCount;
            nrOfChannels = parent.nrOfChannels;
            schedulingPeriod = parent.schedulingPeriod;
            @display("p=180,60");
        }
        urllcScheduler: UrllcScheduler {
            gateSize = parent.usersCount;
            @display("p=500,60");
        }
        sink: Sink {
            gateSize = parent.usersCount;
            @display("p=350,350");
        }
        user[usersCount]: User {
            schedulingPeriod = parent.schedulingPeriod;
            @display("p=120,200,row,220");
        }
    connections:
        for i = 0..usersCount - 1 {
            scheduler.txScheduling[i] --> user[i].rxScheduling;
            user[i].txPackets --> sink.rxPackets[i];
            user[i].txInfo --> scheduler.rxInfo[i];
            urllcScheduler.txScheduling[i] --> user[i].rxUrllcScheduling;
            user[i].txUrllcPackets --> sink.rxUrllcPackets[i];
            user[i].txUrllcInfo --> urllcScheduler.rxInfo[i];
        }
}
