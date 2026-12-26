# Task 12 – Home Monitoring & Cloud Records (8 marks)

## A. Impact analysis

Adding home monitoring devices and cloud-hosted patient records changes:

- **Threat model**: devices leave the controlled hospital network; cloud provider becomes part of the trust boundary.  
- **Latency**: home devices may have intermittent connectivity; alarms still need local handling.  
- **Scale**: thousands of home devices instead of hundreds of beds.  
- **Data residency & regulation**: patient data may cross jurisdictions.  
- **Update surface**: many more devices to keep patched.

## B. Evaluation of the original design

The original design (hard real-time monitors, clustered database, mobile tablets, SMP imaging) remains sound **inside** the hospital. It does **not** automatically extend to:

- Untrusted home networks,  
- Long-term cloud storage with multi-tenant isolation,  
- Devices that must operate for days on battery with only sporadic connectivity.

## C. Revised plan

1. **Retain** the hospital-side design unchanged (monitors stay hard real-time, database stays clustered).  
2. **Add** a secure edge gateway / API layer that home devices talk to (mutual TLS, device certificates).  
3. **Home devices** run a minimal mobile/IoT OS (or FreeRTOS-class) with local alarm logic; they store a short rolling buffer and upload when online.  
4. **Cloud records**:
   - Encrypt at rest and in transit.  
   - Use a managed database service with geographic replication and strong IAM.  
   - Keep a hospital-side cache / replica for latency-critical queries.  
5. **Identity**: hospital staff and patients use federated identity; home devices use device identity, not user passwords.  
6. **Observability**: every home device reports health; missing heartbeats trigger a workflow.

## D. Defence with evidence and trade-offs

- **Evidence from earlier tasks**: 10 ms alarm requirement forces local real-time OS; cloud round-trips are tens to hundreds of milliseconds → local handling is mandatory.  
- **Buffer and syscall measurements**: home devices have limited CPU and battery; large buffers and few syscalls matter.  
- **Process vs thread**: home firmware should be simple processes or even a single-address-space RTOS to keep the attack surface small.  
- **Trade-offs**:
  - Extra complexity of the gateway and certificate management vs the safety of never exposing the core database directly.  
  - Local storage on home devices vs pure cloud (privacy and offline capability win).  
  - Cost of a managed cloud service vs building a multi-site distributed database from scratch.

**Final stance**: keep the original hospital design, wrap it with a secure edge + cloud tier, and treat home devices as a distinct, constrained OS class.
