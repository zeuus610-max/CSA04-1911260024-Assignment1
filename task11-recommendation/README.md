# Task 11 – Overall Recommendation (4 marks)

## Per-environment design

| Environment            | OS type              | Kernel structure     | Key services kept                  | Protection / I/O                  | Main risk if wrong choice |
|------------------------|----------------------|----------------------|------------------------------------|-----------------------------------|---------------------------|
| Bedside monitors       | Hard real-time       | Microkernel / small RTOS | Scheduling, I/O, error detection  | Memory protection, DMA/interrupt | Missed alarm → patient harm |
| Nurses’ tablets        | Mobile               | Modular (Linux-based) | UI, power, communications         | App sandbox, encryption           | Battery death mid-shift   |
| Doctors’ workstations  | Desktop              | Hybrid / modular     | Full desktop services             | User accounts, file ACLs          | Usability / malware       |
| Patient database       | Clustered Linux      | Modular              | FS, networking, recovery          | Strong auth, encryption, audit    | Downtime → lost records   |
| MRI imaging server     | SMP multiprocessor   | Modular              | High-throughput I/O, threads      | DMA, large-memory support         | Slow reconstruction       |
| Inter-hospital link    | Distributed          | (any of above)       | Secure communications             | TLS, mutual auth                  | Data breach / partition   |

## Suitability for growth to three hospitals

- Start with one ward (40 monitors + 10 tablets) using the same building blocks.  
- Scale the database cluster and add more SMP imaging nodes.  
- Three hospitals become three independent sites linked by a secure distributed layer (replication of selected records, never a single shared kernel).

## Alternative – virtual machines on two large servers

- Monitor response time suffers from hypervisor scheduling and extra latency.  
- Overhead reduces the number of monitors that can be hosted.  
- A hypervisor bug or host failure takes many virtual monitors down at once.  
- Real-time VMs exist but add complexity and still cannot match bare-metal hard real-time for 10 ms alarms.

**Conclusion**: specialised OS per class of device, clustered database, SMP imaging, distributed multi-site – not one general-purpose OS or a pure VM farm.
