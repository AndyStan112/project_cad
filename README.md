# 5G radio scheduler

Adapted from the RadioSch2 lab 2 example from the course, retaining Source, MyQ, Scheduler, Sink, User and queue-report/grant messages. Changes implemented with OpenAI Codex. The original example is distributed under LGPL-3.0-or-later; see the [GNU LGPL 3.0](https://www.gnu.org/licenses/lgpl-3.0.html).

Assignment: https://staff.cs.upt.ro/~todinca/cad/5G_sched.html

Run `./run.sh` in this directory for eMBB, or `./run.sh -u Qtenv -c EmBB` for the GUI. Import this directory as an existing project into the OMNeT++ IDE. Refresh the project with F5, then right-click EmBB.launch and choose Run As > EmBB (or select EmBB in Run > Run Configurations > OMNeT++ Simulation). This launch configuration selects the executable, omnetpp.ini, EmBB configuration and Qtenv explicitly. Use Run rather than Debug for the graphical simulation. The makefrag selects DWARF 4 debug information for compatibility with the IDE binary parser. Set OMNETPP_ROOT for another OMNeT++ installation.

Each generated packet represents one fixed-size radio block occupying one PRB for one 1 ms cycle. The scheduler distributes up to nrOfChannels blocks per cycle by round robin, skipping empty queues. Queue reports use ql_info; grants use nrBlocks. Each queue prepares transmission copies and retains originals until cycle completion; copies reach the sink at the end of the cycle. Completion runs before the next allocation. An arrival after allocation waits for the next cycle.

URLLC source, separate queue, scheduler and connections are present but inactive. TODO comments describe the remaining URLLC work, including the 0.1 ms timer, shared PRB access, overwriting and priority retransmission. URLLC messages currently raise an error until these handlers are implemented.

EmBB uses about 50% offered load with the default three users and 30 PRBs. EmBBOverload uses about 200%. EmBBDrain sends five blocks per user through one PRB and drains all fifteen blocks. Select a configuration with `./run.sh -u Cmdenv -c EmBBDrain`.

Results in results/ include generated, queued, in-flight, allocated, completed and received block counts, queue lengths, PRB allocations, throughput and per-user delay. Delay includes the complete radio cycle. Blocks still queued or in flight at the time limit are not counted as received.
